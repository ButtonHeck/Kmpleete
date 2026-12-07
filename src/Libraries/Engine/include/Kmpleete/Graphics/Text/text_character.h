#pragma once

#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Graphics/colors.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Properties description of a single character in a font
        struct TextCharacter
        {
            Math::Vec2F uvMin;
            Math::Vec2F uvMax;
            Math::Vec2I size;
            Math::Vec2I bearing;
            UInt32 advance;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextCharacter>::value);
        static_assert(IsCopyAssignable<TextCharacter>::value);
        static_assert(IsTriviallyCopyable<TextCharacter>::value);
        static_assert(IsMoveConstructible<TextCharacter>::value);
        static_assert(IsMoveAssignable<TextCharacter>::value);
        static_assert(IsTriviallyMoveConstructible<TextCharacter>::value);
        static_assert(IsTriviallyMoveAssignable<TextCharacter>::value);


        //! Description of a single character's vertex for rendering
        struct TextCharacterVertex
        {
            Math::Vec2F position;
            Math::Vec2F uv;
            Colors::Color_8I color;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextCharacterVertex>::value);
        static_assert(IsCopyAssignable<TextCharacterVertex>::value);
        static_assert(IsTriviallyCopyable<TextCharacterVertex>::value);
        static_assert(IsMoveConstructible<TextCharacterVertex>::value);
        static_assert(IsMoveAssignable<TextCharacterVertex>::value);
        static_assert(IsTriviallyMoveConstructible<TextCharacterVertex>::value);
        static_assert(IsTriviallyMoveAssignable<TextCharacterVertex>::value);


        //! Font vertices with its corresponding bonding box in window coordinates
        struct TextVerticesBuffer
        {
            Vector<TextCharacterVertex> vertices;
            Math::Rect2F boundingBox;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextVerticesBuffer>::value);
        static_assert(IsCopyAssignable<TextVerticesBuffer>::value);
        static_assert(IsMoveConstructible<TextVerticesBuffer>::value);
        static_assert(IsMoveAssignable<TextVerticesBuffer>::value);
    }
}