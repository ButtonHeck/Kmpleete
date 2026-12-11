#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/pointers.h"
#include "Kmpleete/Graphics/Text/font_parameters.h"
#include "Kmpleete/Graphics/Text/text_character.h"
#include "Kmpleete/Graphics/Text/text_buffer_constraints.h"
#include "Kmpleete/Graphics/image.h"
#include "Kmpleete/Graphics/colors.h"
#include "Kmpleete/Localization/localization_base.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Math/viewport_coordinate.h"
#include "Kmpleete/Profile/profiler.h"


struct FT_FaceRec_;


namespace Kmpleete
{
    namespace Graphics
    {
        struct TextBufferCoordinate;


        //! Font atlas containing an atlas image and a map of FontCharacters for a single locale. 
        class KMP_API FontAtlas
        {
            KMP_DISABLE_COPY_MOVE(FontAtlas)
            KMP_PROFILE_CONSTRUCTOR_DECLARE()

        public:
            FontAtlas(FT_FaceRec_* freetypeFace, const FontParameters& parameters, const Localization::CodepointVector& codepoints);
            ~FontAtlas() = default;

            KMP_NODISCARD TextVerticesBuffer GenerateTextVertices(const WString& text, const TextBufferCoordinate& coordinate, const Math::Size2F& viewportSize, 
                                                                  float scale, const Colors::Color_8I& color, const TextBufferConstraints& constraints) const;
            KMP_NODISCARD TextVerticesBuffer GenerateTextVertices(const WString& text, const TextBufferCoordinate& coordinate, const Math::Size2F& viewportSize, 
                                                                  float scale, float pixelSize, const Colors::Color_8I& color, const TextBufferConstraints& constraints) const;
            KMP_NODISCARD const Image& GetImage() const noexcept;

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

            //! data required for text vertices generation process
            struct GeneratorContext
            {
                const float overallScale;
                const float alignedScaledLineHeight;
                const Math::Size2F& viewportSize;
                const Math::Point2F viewportCoordinateMin;
                const TextBufferConstraints& constraints;
                const float viewportBeginX;
                const float viewportWidthConstraint;

                GeneratorContext(float overallScale, float alignedLineHeight, const Math::Size2F& viewportSize, const TextBufferConstraints& constraints, float viewportBeginX)
                    : overallScale(overallScale)
                    , alignedScaledLineHeight(alignedLineHeight * overallScale)
                    , viewportSize(viewportSize)
                    , viewportCoordinateMin({ 0.0f, 0.0f })
                    , constraints(constraints)
                    , viewportBeginX(viewportBeginX)
                    , viewportWidthConstraint(constraints.normalizedWidthConstraint * viewportSize.x)
                {}
            };

        private:
            void _BuildAtlas(const Localization::CodepointVector& codepoints);
            void _BuildAtlasData(const Localization::CodepointVector& codepoints, Vector<RenderedGlyph>& renderedGlyphs, BinaryBuffer& glyphPixels);
            void _BuildAtlasCharactersAndImage(const Localization::CodepointVector& codepoints, const Vector<RenderedGlyph>& renderedGlyphs, const BinaryBuffer& glyphPixels);

            KMP_NODISCARD bool _LoadChar(const Localization::Codepoint& codepoint);
            KMP_NODISCARD bool _RenderGlyph();
            KMP_NODISCARD bool _GenerateTextVertex(const wchar_t& c, float& x, float& y, TextVerticesBuffer& textBuffer, const Colors::Color_8I& color, const GeneratorContext& context, 
                                                   SizeT& charIndex, SizeT& wordBeginIndex, bool& previousCharIsWhitespace) const;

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