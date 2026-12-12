#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/pointers.h"
#include "Kmpleete/Graphics/Text/font_parameters.h"
#include "Kmpleete/Graphics/Text/text_character.h"
#include "Kmpleete/Graphics/image.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Profile/profiler.h"


struct FT_FaceRec_;


namespace Kmpleete
{
    namespace Graphics
    {
        //! Font atlas containing an atlas image and a map of FontCharacters for a single locale. 
        class KMP_API FontAtlas
        {
            KMP_DISABLE_COPY_MOVE(FontAtlas)
            KMP_PROFILE_CONSTRUCTOR_DECLARE()

        public:
            FontAtlas(FT_FaceRec_* freetypeFace, const FontParameters& parameters, const Localization::CodepointVector& codepoints);
            ~FontAtlas() = default;

            KMP_NODISCARD const Image& GetImage() const noexcept;
            KMP_NODISCARD const HashMap<Localization::Codepoint, TextCharacter>& GetTextCharacters() const noexcept;

        private:
            //! Intermediate description of a single rasterized glyph used to build the atlas in one pass.
            struct RenderedGlyph
            {
                Localization::Codepoint codepoint;
                SizeT pixelOffset;
                int width;
                int height;
                int bearingX;
                int bearingY;
                UInt32 advance;
            };

        private:
            void _BuildAtlas(const Localization::CodepointVector& codepoints);
            void _BuildAtlasData(const Localization::CodepointVector& codepoints, Vector<RenderedGlyph>& renderedGlyphs, BinaryBuffer& glyphPixels);
            void _BuildAtlasCharactersAndImage(const Localization::CodepointVector& codepoints, const Vector<RenderedGlyph>& renderedGlyphs, const BinaryBuffer& glyphPixels);

            KMP_NODISCARD bool _LoadChar(const Localization::Codepoint& codepoint);
            KMP_NODISCARD bool _RenderGlyph();

        private:
            FT_FaceRec_* _freetypeFace;
            const FontParameters& _parameters;
            unsigned int _width;
            unsigned int _height;
            HashMap<Localization::Codepoint, TextCharacter> _textCharacters;
            UPtr<Image> _atlasImage;
        };
        //--------------------------------------------------------------------------
    }
}