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
            static constexpr auto VerticesPerChar = 6;


            //! Data required for text vertices generation process that is constant for all vertices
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

            //! Data required for text vertices generation process that is changing each time a new character is processed
            struct DynamicContext
            {
                float& x;
                float& y;
                TextVerticesBuffer& textBuffer;
                SizeT currentCharIndex;
                SizeT wordBeginIndex;
                bool previousCharIsWhitespace;
                float boundingBoxWidthInWrappingPoint;
                Vector<float> boundingBoxWidthsByLine;

                DynamicContext(float& x, float& y, TextVerticesBuffer& textBuffer) noexcept
                    : x(x)
                    , y(y)
                    , textBuffer(textBuffer)
                    , currentCharIndex(0)
                    , wordBeginIndex(0)
                    , previousCharIsWhitespace(false)
                    , boundingBoxWidthInWrappingPoint(0.0f)
                    , boundingBoxWidthsByLine({{ 0.0f }})
                {}
            };
            //--------------------------------------------------------------------------


            bool GenerateTextVertex(const wchar_t& c, const HashMap<Localization::Codepoint, TextCharacter>& textCharacters, 
                                    const StaticContext& staticContext, DynamicContext& dynamicContext)
            {
                const auto fontCharIter = textCharacters.find(c);
                if (fontCharIter == textCharacters.cend())
                {
                    ++dynamicContext.currentCharIndex;
                    return true;
                }

                if (dynamicContext.previousCharIsWhitespace && c != Whitespace)
                {
                    dynamicContext.wordBeginIndex = dynamicContext.currentCharIndex;
                }

                const auto& fontChar = fontCharIter->second;
                const float w = fontChar.size.x * staticContext.overallScale;
                const float h = fontChar.size.y * staticContext.overallScale;

                float xpos = dynamicContext.x + fontChar.bearing.x * staticContext.overallScale;
                if ((staticContext.viewportWidthConstraint > 0.0f) && ((xpos + w) >= staticContext.viewportBeginX + staticContext.viewportWidthConstraint))
                {
                    if (staticContext.constraints.textWrapping == TextWrapping::ByChar)
                    {
                        dynamicContext.x = staticContext.viewportBeginX;
                        dynamicContext.y += staticContext.alignedScaledLineHeight;
                        dynamicContext.textBuffer.metrics.lineCount++;
                        dynamicContext.boundingBoxWidthsByLine.push_back(0.0f);
                        dynamicContext.textBuffer.metrics.boundingBox.size.y += staticContext.alignedScaledLineHeight;
                        xpos = dynamicContext.x + fontChar.bearing.x * staticContext.overallScale;
                    }
                    else if (staticContext.constraints.textWrapping == TextWrapping::ByWord)
                    {
                        dynamicContext.x = staticContext.viewportBeginX;
                        dynamicContext.y += staticContext.alignedScaledLineHeight;
                        const auto noCompletedWordsInCurrentLine = dynamicContext.boundingBoxWidthInWrappingPoint == 0.0f;
                        if (noCompletedWordsInCurrentLine)
                        {
                            dynamicContext.textBuffer.metrics.lineCount++;
                            dynamicContext.boundingBoxWidthsByLine.push_back(0.0f);
                            dynamicContext.textBuffer.metrics.boundingBox.size.y += staticContext.alignedScaledLineHeight;
                            xpos = dynamicContext.x + fontChar.bearing.x * staticContext.overallScale;
                        }
                        else
                        {
                            dynamicContext.boundingBoxWidthsByLine[dynamicContext.textBuffer.metrics.lineCount - 1] = dynamicContext.boundingBoxWidthInWrappingPoint;
                            dynamicContext.boundingBoxWidthInWrappingPoint = 0.0f;
                            dynamicContext.textBuffer.metrics.lineCount++;
                            dynamicContext.boundingBoxWidthsByLine.push_back(0.0f);
                            dynamicContext.textBuffer.metrics.boundingBox.size.y += staticContext.alignedScaledLineHeight;
                            const auto truncateCount = (dynamicContext.currentCharIndex - dynamicContext.wordBeginIndex) * VerticesPerChar;
                            dynamicContext.textBuffer.vertices.resize(dynamicContext.textBuffer.vertices.size() - truncateCount);
                            dynamicContext.currentCharIndex = dynamicContext.wordBeginIndex;
                            return true;
                        }
                    }
                }
                if (staticContext.constraints.maxLineCount > 0 && dynamicContext.textBuffer.metrics.lineCount > staticContext.constraints.maxLineCount)
                {
                    dynamicContext.textBuffer.metrics.lineCount = staticContext.constraints.maxLineCount;
                    dynamicContext.textBuffer.metrics.boundingBox.size.y -= staticContext.alignedScaledLineHeight;
                    return false;
                }

                const float ypos = dynamicContext.y + (fontChar.size.y - fontChar.bearing.y) * staticContext.overallScale;

                const auto p1 = Math::MappedPoint({ xpos, ypos - h },     staticContext.viewportCoordinateMin, staticContext.viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);
                const auto p2 = Math::MappedPoint({ xpos, ypos },         staticContext.viewportCoordinateMin, staticContext.viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);
                const auto p3 = Math::MappedPoint({ xpos + w, ypos },     staticContext.viewportCoordinateMin, staticContext.viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);
                const auto p4 = Math::MappedPoint({ xpos + w, ypos - h }, staticContext.viewportCoordinateMin, staticContext.viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);

                dynamicContext.textBuffer.vertices.push_back({ p1, fontChar.uvMin, staticContext.color });
                dynamicContext.textBuffer.vertices.push_back({ p2, Math::Vec2F(fontChar.uvMin.x, fontChar.uvMax.y), staticContext.color });
                dynamicContext.textBuffer.vertices.push_back({ p3, fontChar.uvMax, staticContext.color });

                dynamicContext.textBuffer.vertices.push_back({ p1, fontChar.uvMin, staticContext.color });
                dynamicContext.textBuffer.vertices.push_back({ p3, fontChar.uvMax, staticContext.color });
                dynamicContext.textBuffer.vertices.push_back({ p4, Math::Vec2F(fontChar.uvMax.x, fontChar.uvMin.y), staticContext.color });

                dynamicContext.x += (fontChar.advance >> 6) * staticContext.overallScale;
                auto& currentLineWidth = dynamicContext.boundingBoxWidthsByLine[dynamicContext.textBuffer.metrics.lineCount - 1];
                const auto currentMaxWidth = xpos + w - dynamicContext.textBuffer.metrics.boundingBox.position.x;
                currentLineWidth = Math::Max(currentLineWidth, currentMaxWidth);

                dynamicContext.previousCharIsWhitespace = (c == Whitespace);
                if (dynamicContext.previousCharIsWhitespace)
                {
                    dynamicContext.boundingBoxWidthInWrappingPoint = Math::Max(dynamicContext.boundingBoxWidthInWrappingPoint, currentLineWidth);
                }

                ++dynamicContext.currentCharIndex;
                return true;
            }
            //--------------------------------------------------------------------------
        }


        TextVerticesBuffer TextBufferGenerator::GenerateTextVertices(const WString& text, const HashMap<Localization::Codepoint, TextCharacter>& textCharacters, const TextBufferCoordinate& coordinate,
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
            TextVerticesBuffer textBuffer{
                Vector<TextCharacterVertex>(),
                TextVerticesBufferMetrics{
                    .boundingBox = Math::Rect2F{ { x, y - boundingBoxTopOffset }, { 0, staticContext.alignedScaledLineHeight } },
                    .lineCount = 1 
                }
            };
            textBuffer.vertices.reserve(VerticesPerChar * text.size());

            auto dynamicContext = DynamicContext(x, y, textBuffer);
            for (dynamicContext.currentCharIndex; dynamicContext.currentCharIndex < text.size();)
            {
                const auto& c = text[dynamicContext.currentCharIndex];
                if (not GenerateTextVertex(c, textCharacters, staticContext, dynamicContext))
                {
                    break;
                }
            }

            for (const auto& lineWidth : dynamicContext.boundingBoxWidthsByLine)
            {
                textBuffer.metrics.boundingBox.size.x = Math::Max(textBuffer.metrics.boundingBox.size.x, lineWidth);
            }

            return textBuffer;
        }}
        //--------------------------------------------------------------------------
    }
}