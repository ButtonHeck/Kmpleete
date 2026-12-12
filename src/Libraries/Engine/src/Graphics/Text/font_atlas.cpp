#include "Kmpleete/Graphics/Text/font_atlas.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Graphics/graphics_base.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Math/math.h"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <cstring>


namespace Kmpleete
{
    namespace Graphics
    {
        static constexpr wchar_t Whitespace = ' ';
        static constexpr auto VerticesPerChar = 6;


        FontAtlas::FontAtlas(FT_FaceRec_* freetypeFace, const FontParameters& parameters, const Localization::CodepointVector& codepoints)
            : KMP_PROFILE_CONSTRUCTOR_START_BASE_CLASS()
              _freetypeFace(freetypeFace)
            , _parameters(parameters)
            , _width(0)
            , _height(0)
            , _atlasImage(nullptr)
        {
            KMP_ASSERT(_freetypeFace);

            _BuildAtlas(codepoints);

            KMP_ASSERT(_width > 0 && _height > 0 && _atlasImage);
            KMP_PROFILE_CONSTRUCTOR_END()
        }
        //--------------------------------------------------------------------------

        TextVerticesBuffer FontAtlas::GenerateTextVertices(const WString& text, const TextBufferCoordinate& coordinate, const Math::Size2F& viewportSize, 
                                                           float scale, const Colors::Color_8I& color, const TextBufferConstraints& constraints) const
        {
            return GenerateTextVertices(text, coordinate, viewportSize, scale, float(_parameters.sizeMetrics.xPixelsPerEM), color, constraints);
        }
        //--------------------------------------------------------------------------

        TextVerticesBuffer FontAtlas::GenerateTextVertices(const WString& text, const TextBufferCoordinate& coordinate, const Math::Size2F& viewportSize,
                                                           float scale, float pixelSize, const Colors::Color_8I& color, const TextBufferConstraints& constraints) const KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(_parameters.sizeMetrics.xPixelsPerEM > 0);

            Math::ViewportCoordinate absoluteCoordinate = coordinate.viewportCoordinate;
            absoluteCoordinate.ToAbsolute(viewportSize);
            float x = absoluteCoordinate.GetCoordinate().x;
            float y = absoluteCoordinate.GetCoordinate().y;

            TextBufferConstraints fixedConstraints = constraints;
            if ((fixedConstraints.textWrapping != TextWrapping::ByChar) && (text.find(Whitespace) == WString::npos))
            {
                fixedConstraints.textWrapping = TextWrapping::ByChar;
            }

            const auto staticContext = GeneratorStaticContext(
                pixelSize / float(_parameters.sizeMetrics.xPixelsPerEM) * scale,
                float(_parameters.sizeMetrics.alignedHeight),
                viewportSize, fixedConstraints, x, color
            );

            if (coordinate.anchor == CoordinateLineAnchor::AscendLine)
            {
                y += float(_parameters.sizeMetrics.boundingBoxMaxY) * staticContext.overallScale;
            }
            else if (coordinate.anchor == CoordinateLineAnchor::DescendLine)
            {
                y += float(_parameters.sizeMetrics.boundingBoxMinY) * staticContext.overallScale;
            }

            const auto boundingBoxTopOffset = staticContext.overallScale * float(_parameters.sizeMetrics.boundingBoxMaxY);
            TextVerticesBuffer textBuffer{
                Vector<TextCharacterVertex>(),
                TextVerticesBufferMetrics{
                    .boundingBox = Math::Rect2F{ { x, y - boundingBoxTopOffset }, { 0, staticContext.alignedScaledLineHeight } },
                    .lineCount = 1 
                }
            };
            textBuffer.vertices.reserve(VerticesPerChar * text.size());

            auto dynamicContext = GeneratorDynamicContext(x, y, textBuffer);
            for (dynamicContext.currentCharIndex; dynamicContext.currentCharIndex < text.size();)
            {
                const auto& c = text[dynamicContext.currentCharIndex];
                if (not _GenerateTextVertex(c, staticContext, dynamicContext))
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

        const Image& FontAtlas::GetImage() const noexcept
        {
            return *_atlasImage.get();
        }
        //--------------------------------------------------------------------------

        void FontAtlas::_BuildAtlas(const Localization::CodepointVector& codepoints) KMP_PROFILING(ProfileLevelImportant)
        {
            KMP_ASSERT(_freetypeFace);

            Vector<RenderedGlyph> renderedGlyphs;
            renderedGlyphs.reserve(codepoints.size());

            BinaryBuffer glyphPixels;

            _BuildAtlasData(codepoints, renderedGlyphs, glyphPixels);
            _BuildAtlasCharactersAndImage(codepoints, renderedGlyphs, glyphPixels);
        }}
        //--------------------------------------------------------------------------

        void FontAtlas::_BuildAtlasData(const Localization::CodepointVector& codepoints, Vector<RenderedGlyph>& renderedGlyphs, BinaryBuffer& glyphPixels) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            for (const auto& codepoint : codepoints)
            {
                if (not _LoadChar(codepoint))
                {
                    continue;
                }
                if (not _RenderGlyph())
                {
                    continue;
                }

                const auto& bitmap = _freetypeFace->glyph->bitmap;
                const auto pixelOffset = glyphPixels.size();
                const auto glyphSize = SizeT(bitmap.width) * SizeT(bitmap.rows);

                if (glyphSize > 0)
                {
                    glyphPixels.resize(pixelOffset + glyphSize);

                    const auto pitch = bitmap.pitch;
                    for (unsigned int y = 0; y < bitmap.rows; y++)
                    {
                        const UByte* sourceRow = (pitch >= 0)
                            ? bitmap.buffer + SizeT(y) * SizeT(pitch)
                            : bitmap.buffer + SizeT(bitmap.rows - 1 - y) * SizeT(-pitch);

                        std::memcpy(glyphPixels.data() + pixelOffset + SizeT(y) * bitmap.width,
                                    sourceRow, bitmap.width);
                    }
                }

                renderedGlyphs.push_back(RenderedGlyph{
                    codepoint,
                    pixelOffset,
                    int(bitmap.width),
                    int(bitmap.rows),
                    _freetypeFace->glyph->bitmap_left,
                    _freetypeFace->glyph->bitmap_top,
                    UInt32(_freetypeFace->glyph->advance.x)
                });

                _width += bitmap.width + 1;
                _height = Math::Max(_height, static_cast<unsigned int>(bitmap.rows));
            }

            KMP_ASSERT(_width > 0 && _height > 0);
        }}
        //--------------------------------------------------------------------------

        void FontAtlas::_BuildAtlasCharactersAndImage(const Localization::CodepointVector& codepoints, const Vector<RenderedGlyph>& renderedGlyphs, const BinaryBuffer& glyphPixels) KMP_PROFILING(ProfileLevelImportantVerbose)
        {
            BinaryBuffer atlasBuffer(SizeT(_width) * SizeT(_height), 0);
            unsigned int offsetX = 0;
            _textCharacters.reserve(codepoints.size());

            for (const auto& glyph : renderedGlyphs)
            {
                if (glyph.width > 0 && glyph.height > 0)
                {
                    for (int y = 0; y < glyph.height; y++)
                    {
                        std::memcpy(atlasBuffer.data() + SizeT(y) * _width + offsetX,
                                    glyphPixels.data() + glyph.pixelOffset + SizeT(y) * SizeT(glyph.width),
                                    SizeT(glyph.width));
                    }
                }

                const Graphics::TextCharacter character = {
                    .uvMin = { float(offsetX) / float(_width), 0.0f },
                    .uvMax = { float(offsetX + glyph.width) / float(_width), float(glyph.height) / float(_height) },
                    .size = { glyph.width, glyph.height },
                    .bearing = { glyph.bearingX, glyph.bearingY },
                    .advance = glyph.advance
                };

                _textCharacters.insert_or_assign(glyph.codepoint, character);
                offsetX += static_cast<unsigned int>(glyph.width) + 1;
            }

            _atlasImage.reset(new Image(atlasBuffer.data(), int(atlasBuffer.size()), { int(_width), int(_height) }, Graphics::ImageChannels::Grey));
        }}
        //--------------------------------------------------------------------------

        bool FontAtlas::_LoadChar(const Localization::Codepoint& codepoint)
        {
            KMP_ASSERT(_freetypeFace);

            return (FT_Load_Char(_freetypeFace, codepoint, FT_LOAD_RENDER) == FT_Err_Ok);
        }
        //--------------------------------------------------------------------------

        bool FontAtlas::_RenderGlyph()
        {
            KMP_ASSERT(_freetypeFace);

            return (FT_Render_Glyph(_freetypeFace->glyph, FT_RENDER_MODE_SDF) == FT_Err_Ok);
        }
        //--------------------------------------------------------------------------

        bool FontAtlas::_GenerateTextVertex(const wchar_t& c, const GeneratorStaticContext& staticContext, GeneratorDynamicContext& dynamicContext) const
        {
            const auto fontCharIter = _textCharacters.find(c);
            if (fontCharIter == _textCharacters.cend())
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
}
