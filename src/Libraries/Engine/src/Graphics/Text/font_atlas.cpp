#include "Kmpleete/Graphics/Text/font_atlas.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Graphics/Text/text_buffer_constraints.h"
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

            const auto fontReferenceScale = pixelSize / float(_parameters.sizeMetrics.xPixelsPerEM);
            const auto overallScale = fontReferenceScale * scale;
            const auto boundingBoxTopOffset = overallScale * float(_parameters.sizeMetrics.boundingBoxMaxY);
            const auto alignedScaledHeight = float(_parameters.sizeMetrics.alignedHeight) * overallScale;
            const auto viewportCoordinateMin = Math::Point2F{ 0.0f, 0.0f };
            const auto viewportBeginX = x;
            const auto viewportWidthConstraint = constraints.normalizedWidthConstraint * viewportSize.x;

            if (coordinate.anchor == CoordinateLineAnchor::AscendLine)
            {
                y += float(_parameters.sizeMetrics.boundingBoxMaxY) * overallScale;
            }
            else if (coordinate.anchor == CoordinateLineAnchor::DescendLine)
            {
                y += float(_parameters.sizeMetrics.boundingBoxMinY) * overallScale;
            }

            TextVerticesBuffer textBuffer{
                Vector<TextCharacterVertex>(),
                TextVerticesBufferMetrics{
                    .boundingBox = Math::Rect2F{ { x, y - boundingBoxTopOffset }, { 0, alignedScaledHeight } },
                    .lineCount = 1 
                }
            };
            textBuffer.vertices.reserve(6 * text.size());

            for (const auto& c : text)
            {
                _GenerateTextVertex(c, x, y, textBuffer, overallScale, viewportCoordinateMin, viewportSize, color, viewportBeginX, viewportWidthConstraint, alignedScaledHeight);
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

        void FontAtlas::_GenerateTextVertex(const wchar_t& c, float& x, float& y, TextVerticesBuffer& textBuffer, float scale, 
                                            const Math::Point2F& viewportMin, const Math::Size2F& viewportSize, const Colors::Color_8I& color, 
                                            float viewportBeginX, float viewportWidthConstraint, float alignedScaledHeight) const
        {
            const auto fontCharIter = _textCharacters.find(c);
            if (fontCharIter == _textCharacters.cend())
            {
                return;
            }

            const auto& fontChar = fontCharIter->second;
            const float w = fontChar.size.x * scale; 
            const float h = fontChar.size.y * scale;

            float xpos = x + fontChar.bearing.x * scale;
            if (viewportWidthConstraint > 0.0f && (xpos + w) >= viewportBeginX + viewportWidthConstraint)
            {
                x = viewportBeginX;
                y += alignedScaledHeight;
                textBuffer.metrics.lineCount++;
                textBuffer.metrics.boundingBox.size.y += alignedScaledHeight;
                xpos = x + fontChar.bearing.x * scale;
            }

            float ypos = y + (fontChar.size.y - fontChar.bearing.y) * scale;

            const auto p1 = Math::MappedPoint({ xpos, ypos - h },     viewportMin, viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);
            const auto p2 = Math::MappedPoint({ xpos, ypos },         viewportMin, viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);
            const auto p3 = Math::MappedPoint({ xpos + w, ypos },     viewportMin, viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);
            const auto p4 = Math::MappedPoint({ xpos + w, ypos - h }, viewportMin, viewportSize, Math::ViewportCoordinate::MinNDC, Math::ViewportCoordinate::MaxNDC);

            textBuffer.vertices.push_back({ p1, fontChar.uvMin, color });
            textBuffer.vertices.push_back({ p2, Math::Vec2F(fontChar.uvMin.x, fontChar.uvMax.y), color });
            textBuffer.vertices.push_back({ p3, fontChar.uvMax, color });

            textBuffer.vertices.push_back({ p1, fontChar.uvMin, color });
            textBuffer.vertices.push_back({ p3, fontChar.uvMax, color });
            textBuffer.vertices.push_back({ p4, Math::Vec2F(fontChar.uvMax.x, fontChar.uvMin.y), color });

            x += (fontChar.advance >> 6) * scale;
            auto& boundingBox = textBuffer.metrics.boundingBox;
            boundingBox.size.x = Math::Max(boundingBox.size.x, x - boundingBox.position.x);
        }
        //--------------------------------------------------------------------------
    }
}
