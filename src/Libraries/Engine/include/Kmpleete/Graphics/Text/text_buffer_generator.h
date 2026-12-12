#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Graphics/colors.h"
#include "Kmpleete/Graphics/Text/text_character.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Localization/localization_base.h"


namespace Kmpleete
{
    namespace Graphics
    {
        struct FontParameters;
        struct TextBufferConstraints;


        //! Dedicated text buffers generation functions
        namespace TextBufferGenerator
        {
            KMP_API TextVerticesBuffer GenerateTextVertices(const WString& text, const HashMap<Localization::Codepoint, TextCharacter>& textCharacters, const TextBufferCoordinate& coordinate, 
                                                            const Math::Size2F& viewportSize, float scale, float pixelSize, const Colors::Color_8I& color, 
                                                            const TextBufferConstraints& constraints, const FontParameters& fontParameters);
        };
        //--------------------------------------------------------------------------
    }
}