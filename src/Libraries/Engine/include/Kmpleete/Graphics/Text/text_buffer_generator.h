#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Graphics/colors.h"
#include "Kmpleete/Graphics/Text/glyph.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Localization/localization_base.h"


namespace Kmpleete
{
    namespace Graphics
    {
        struct FontParameters;
        struct TextBufferConstraints;


        //! Dedicated glyph buffers generation functions
        namespace TextBufferGenerator
        {
            KMP_API GlyphBuffer GenerateGlyphBuffer(const WString& text, const HashMap<Localization::Codepoint, Glyph>& glyphs, const TextBufferCoordinate& coordinate,
                                                    const Math::Size2F& viewportSize, float scale, float pixelSize, const Colors::Color_8I& color, 
                                                    const TextBufferConstraints& constraints, const FontParameters& fontParameters);
        };
        //--------------------------------------------------------------------------
    }
}