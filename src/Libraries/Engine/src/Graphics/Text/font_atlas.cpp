#include "Kmpleete/Graphics/Text/font_atlas.h"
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

        const Image& FontAtlas::GetImage() const noexcept
        {
            KMP_ASSERT(_atlasImage);

            return *_atlasImage.get();
        }
        //--------------------------------------------------------------------------

        const HashMap<Localization::Codepoint, Glyph>& FontAtlas::GetGlyphs() const noexcept
        {
            return _glyphs;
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
            _glyphs.reserve(codepoints.size());

            for (const auto& renderedGlyph : renderedGlyphs)
            {
                if (renderedGlyph.width > 0 && renderedGlyph.height > 0)
                {
                    for (int y = 0; y < renderedGlyph.height; y++)
                    {
                        std::memcpy(atlasBuffer.data() + SizeT(y) * _width + offsetX,
                                    glyphPixels.data() + renderedGlyph.pixelOffset + SizeT(y) * SizeT(renderedGlyph.width),
                                    SizeT(renderedGlyph.width));
                    }
                }

                const Graphics::Glyph glyph = {
                    .uvMin = { float(offsetX) / float(_width), 0.0f },
                    .uvMax = { float(offsetX + renderedGlyph.width) / float(_width), float(renderedGlyph.height) / float(_height) },
                    .size = { renderedGlyph.width, renderedGlyph.height },
                    .bearing = { renderedGlyph.bearingX, renderedGlyph.bearingY },
                    .advance = renderedGlyph.advance
                };

                _glyphs.insert_or_assign(renderedGlyph.codepoint, glyph);
                offsetX += static_cast<unsigned int>(renderedGlyph.width) + 1;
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
    }
}
