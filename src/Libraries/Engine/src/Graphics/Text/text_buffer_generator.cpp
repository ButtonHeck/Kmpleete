#include "Kmpleete/Graphics/Text/text_buffer_generator.h"
#include "Kmpleete/Graphics/Text/text_buffer_constraints.h"
#include "Kmpleete/Graphics/Text/font_parameters.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Math/math.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    namespace Graphics
    {
        namespace
        {
            static constexpr wchar_t Whitespace = ' ';
            static constexpr auto VerticesPerGlyph = 6;


            //! Data required for glyphs vertices generation process that is constant for all glyphs
            struct StaticContext
            {
                const float overallScale;
                const float alignedScaledLineHeight;
                const Math::Size2F& viewportSize;
                const Math::Point2F viewportCoordinateMin;
                const TextBufferConstraints& constraints;
                const float viewportBeginX;
                const float viewportWidthConstraint;
                const Colors::Color_8I& color;

                StaticContext(float overallScale, float alignedLineHeight, const Math::Size2F& viewportSize, 
                              const TextBufferConstraints& constraints, float viewportBeginX, const Colors::Color_8I& color) noexcept
                    : overallScale(overallScale)
                    , alignedScaledLineHeight(alignedLineHeight * overallScale)
                    , viewportSize(viewportSize)
                    , viewportCoordinateMin({ 0.0f, 0.0f })
                    , constraints(constraints)
                    , viewportBeginX(viewportBeginX)
                    , viewportWidthConstraint(constraints.normalizedWidthConstraint * viewportSize.x)
                    , color(color)
                {}
            };
            //--------------------------------------------------------------------------

            //! Data required for glyphs vertices generation process that is changing each time a new character is processed
            struct DynamicContext
            {
                float& x;
                float& y;
                GlyphBuffer& glyphBuffer;
                SizeT currentCharIndex;
                SizeT wordBeginIndex;
                bool previousCharIsWhitespace;
                float boundingBoxWidthInWrappingPoint;
                Vector<float> boundingBoxWidthsByLine;

                DynamicContext(float& x, float& y, GlyphBuffer& glyphBuffer) noexcept
                    : x(x)
                    , y(y)
                    , glyphBuffer(glyphBuffer)
                    , currentCharIndex(0)
                    , wordBeginIndex(0)
                    , previousCharIsWhitespace(false)
                    , boundingBoxWidthInWrappingPoint(0.0f)
                    , boundingBoxWidthsByLine({{ 0.0f }})
                {}
            };
            //--------------------------------------------------------------------------

            //! Utility struct to keep track of currently processed glyph geometry attributes
            struct TextCursor
            {
                const Glyph glyph;
                const float w;
                const float h;
                float xpos;
                float ypos;
            };
            //--------------------------------------------------------------------------

            enum class ConstraintsCheckResult
            {
                Success,
                ContinueNext,
                Finish
            };
            //--------------------------------------------------------------------------


            KMP_NODISCARD ConstraintsCheckResult ProcessConstraints(const StaticContext& stContext, DynamicContext& dynContext, TextCursor& cursor)
            {
                if ((stContext.viewportWidthConstraint > 0.0f) && ((cursor.xpos + cursor.w) >= stContext.viewportBeginX + stContext.viewportWidthConstraint))
                {
                    if (stContext.constraints.textWrapping == TextWrapping::ByChar)
                    {
                        dynContext.x = stContext.viewportBeginX;
                        dynContext.y += stContext.alignedScaledLineHeight;
                        dynContext.glyphBuffer.metrics.lineCount++;
                        dynContext.boundingBoxWidthsByLine.push_back(0.0f);
                        dynContext.glyphBuffer.metrics.boundingBox.size.y += stContext.alignedScaledLineHeight;
                        cursor.xpos = dynContext.x + cursor.glyph.bearing.x * stContext.overallScale;
                        cursor.ypos = dynContext.y + (cursor.glyph.size.y - cursor.glyph.bearing.y) * stContext.overallScale;
                    }
                    else if (stContext.constraints.textWrapping == TextWrapping::ByWord)
                    {
                        dynContext.x = stContext.viewportBeginX;
                        dynContext.y += stContext.alignedScaledLineHeight;
                        const auto noCompletedWordsInCurrentLine = dynContext.boundingBoxWidthInWrappingPoint == 0.0f;
                        if (noCompletedWordsInCurrentLine)
                        {
                            dynContext.glyphBuffer.metrics.lineCount++;
                            dynContext.boundingBoxWidthsByLine.push_back(0.0f);
                            dynContext.glyphBuffer.metrics.boundingBox.size.y += stContext.alignedScaledLineHeight;
                            cursor.xpos = dynContext.x + cursor.glyph.bearing.x * stContext.overallScale;
                            cursor.ypos = dynContext.y + (cursor.glyph.size.y - cursor.glyph.bearing.y) * stContext.overallScale;
                        }
                        else
                        {
                            const auto lineIndex = dynContext.glyphBuffer.metrics.lineCount - 1;
                            KMP_ASSERT(lineIndex >= 0);

                            dynContext.boundingBoxWidthsByLine[lineIndex] = dynContext.boundingBoxWidthInWrappingPoint;
                            dynContext.boundingBoxWidthInWrappingPoint = 0.0f;
                            dynContext.glyphBuffer.metrics.lineCount++;
                            dynContext.boundingBoxWidthsByLine.push_back(0.0f);
                            dynContext.glyphBuffer.metrics.boundingBox.size.y += stContext.alignedScaledLineHeight;
                            const auto truncateCount = (dynContext.currentCharIndex - dynContext.wordBeginIndex) * VerticesPerGlyph;
                            dynContext.glyphBuffer.glyphsVertices.resize(dynContext.glyphBuffer.glyphsVertices.size() - truncateCount);
                            dynContext.currentCharIndex = dynContext.wordBeginIndex;
                            return ConstraintsCheckResult::ContinueNext;
                        }
                    }
                }
                if (stContext.constraints.maxLineCount > 0 && dynContext.glyphBuffer.metrics.lineCount > stContext.constraints.maxLineCount)
                {
                    dynContext.glyphBuffer.metrics.lineCount = stContext.constraints.maxLineCount;
                    dynContext.glyphBuffer.metrics.boundingBox.size.y -= stContext.alignedScaledLineHeight;
                    return ConstraintsCheckResult::Finish;
                }

                return ConstraintsCheckResult::Success;
            }
            //--------------------------------------------------------------------------

            KMP_NODISCARD Array<Math::Point2F, 4> CreateTextCharacterVertices(const StaticContext& stContext, const TextCursor& cursor)
            {
                using namespace Math;

                return Array<Math::Point2F, 4>{
                    MappedPoint({ cursor.xpos,            cursor.ypos - cursor.h }, stContext.viewportCoordinateMin, stContext.viewportSize, ViewportCoordinate::MinNDC, ViewportCoordinate::MaxNDC),
                    MappedPoint({ cursor.xpos,            cursor.ypos },            stContext.viewportCoordinateMin, stContext.viewportSize, ViewportCoordinate::MinNDC, ViewportCoordinate::MaxNDC),
                    MappedPoint({ cursor.xpos + cursor.w, cursor.ypos },            stContext.viewportCoordinateMin, stContext.viewportSize, ViewportCoordinate::MinNDC, ViewportCoordinate::MaxNDC),
                    MappedPoint({ cursor.xpos + cursor.w, cursor.ypos - cursor.h }, stContext.viewportCoordinateMin, stContext.viewportSize, ViewportCoordinate::MinNDC, ViewportCoordinate::MaxNDC)
                };
            }
            //--------------------------------------------------------------------------

            void PushTextVertices(const StaticContext& stContext, DynamicContext& dynContext, const TextCursor& cursor, const Array<Math::Point2F, 4>& positions)
            {
                const auto& glyph = cursor.glyph;

                dynContext.glyphBuffer.glyphsVertices.push_back({ positions[0], glyph.uvMin,                                stContext.color });
                dynContext.glyphBuffer.glyphsVertices.push_back({ positions[1], Math::Vec2F(glyph.uvMin.x, glyph.uvMax.y),  stContext.color });
                dynContext.glyphBuffer.glyphsVertices.push_back({ positions[2], glyph.uvMax,                                stContext.color });

                dynContext.glyphBuffer.glyphsVertices.push_back({ positions[0], glyph.uvMin,                                stContext.color });
                dynContext.glyphBuffer.glyphsVertices.push_back({ positions[2], glyph.uvMax,                                stContext.color });
                dynContext.glyphBuffer.glyphsVertices.push_back({ positions[3], Math::Vec2F(glyph.uvMax.x, glyph.uvMin.y),  stContext.color });
            }
            //--------------------------------------------------------------------------

            void MoveCursorToNextCharacter(const StaticContext& stContext, DynamicContext& dynContext, const TextCursor& cursor, const wchar_t& c)
            {
                const auto lineIndex = dynContext.glyphBuffer.metrics.lineCount - 1;
                KMP_ASSERT(lineIndex >= 0);

                dynContext.x += (cursor.glyph.advance >> 6) * stContext.overallScale;
                auto& currentLineWidth = dynContext.boundingBoxWidthsByLine[lineIndex];
                const auto currentMaxWidth = cursor.xpos + cursor.w - dynContext.glyphBuffer.metrics.boundingBox.position.x;
                currentLineWidth = Math::Max(currentLineWidth, currentMaxWidth);

                dynContext.previousCharIsWhitespace = (c == Whitespace);
                if (dynContext.previousCharIsWhitespace)
                {
                    dynContext.boundingBoxWidthInWrappingPoint = Math::Max(dynContext.boundingBoxWidthInWrappingPoint, currentLineWidth);
                }

                ++dynContext.currentCharIndex;
            }
            //--------------------------------------------------------------------------

            bool GenerateGlyphVerticesForCharacter(const wchar_t& c, const HashMap<Localization::Codepoint, Glyph>& glyphs, const StaticContext& stContext, DynamicContext& dynContext)
            {
                const auto glyphIter = glyphs.find(c);
                if (glyphIter == glyphs.cend())
                {
                    ++dynContext.currentCharIndex;
                    return true;
                }

                if (dynContext.previousCharIsWhitespace && c != Whitespace)
                {
                    dynContext.wordBeginIndex = dynContext.currentCharIndex;
                }

                auto cursor = TextCursor{
                    .glyph = glyphIter->second,
                    .w = glyphIter->second.size.x * stContext.overallScale,
                    .h = glyphIter->second.size.y * stContext.overallScale,
                    .xpos = dynContext.x + glyphIter->second.bearing.x * stContext.overallScale,
                    .ypos = dynContext.y + (glyphIter->second.size.y - glyphIter->second.bearing.y) * stContext.overallScale
                };

                const auto constraintsCheckResult = ProcessConstraints(stContext, dynContext, cursor);
                if (constraintsCheckResult == ConstraintsCheckResult::ContinueNext)
                {
                    return true;
                }
                else if (constraintsCheckResult == ConstraintsCheckResult::Finish)
                {
                    return false;
                }

                const auto positions = CreateTextCharacterVertices(stContext, cursor);
                PushTextVertices(stContext, dynContext, cursor, positions);
                MoveCursorToNextCharacter(stContext, dynContext, cursor, c);

                return true;
            }
            //--------------------------------------------------------------------------
        }


        GlyphBuffer TextBufferGenerator::GenerateGlyphBuffer(const WString& text, const HashMap<Localization::Codepoint, Glyph>& glyphs, const TextBufferCoordinate& coordinate,
                                                             const Math::Size2F& viewportSize, float scale, float pixelSize, const Colors::Color_8I& color, 
                                                             const TextBufferConstraints& constraints, const FontParameters& fontParameters) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(fontParameters.sizeMetrics.xPixelsPerEM > 0);

            Math::ViewportCoordinate absoluteCoordinate = coordinate.viewportCoordinate;
            absoluteCoordinate.ToAbsolute(viewportSize);
            float x = absoluteCoordinate.GetCoordinate().x;
            float y = absoluteCoordinate.GetCoordinate().y;

            const auto staticContext = StaticContext(
                pixelSize / float(fontParameters.sizeMetrics.xPixelsPerEM) * scale,
                float(fontParameters.sizeMetrics.alignedHeight),
                viewportSize, constraints, x, color
            );

            if (coordinate.anchor == CoordinateLineAnchor::AscendLine)
            {
                y += float(fontParameters.sizeMetrics.boundingBoxMaxY) * staticContext.overallScale;
            }
            else if (coordinate.anchor == CoordinateLineAnchor::DescendLine)
            {
                y += float(fontParameters.sizeMetrics.boundingBoxMinY) * staticContext.overallScale;
            }

            const auto boundingBoxTopOffset = staticContext.overallScale * float(fontParameters.sizeMetrics.boundingBoxMaxY);
            GlyphBuffer glyphBuffer{
                Vector<GlyphVertex>(),
                GlyphBufferMetrics{
                    .boundingBox = Math::Rect2F{ { x, y - boundingBoxTopOffset }, { 0, staticContext.alignedScaledLineHeight } },
                    .lineCount = 1 
                }
            };
            glyphBuffer.glyphsVertices.reserve(VerticesPerGlyph * text.size());

            auto dynamicContext = DynamicContext(x, y, glyphBuffer);
            for (dynamicContext.currentCharIndex; dynamicContext.currentCharIndex < text.size();)
            {
                const auto& c = text[dynamicContext.currentCharIndex];
                if (not GenerateGlyphVerticesForCharacter(c, glyphs, staticContext, dynamicContext))
                {
                    break;
                }
            }

            for (const auto& lineWidth : dynamicContext.boundingBoxWidthsByLine)
            {
                glyphBuffer.metrics.boundingBox.size.x = Math::Max(glyphBuffer.metrics.boundingBox.size.x, lineWidth);
            }

            return glyphBuffer;
        }}
        //--------------------------------------------------------------------------
    }
}