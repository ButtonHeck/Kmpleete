#pragma once

#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Properties description of a single character in a font
        struct FontCharacter
        {
            Math::Vec2F uvMin;
            Math::Vec2F uvMax;
            Math::Vec2I size;
            Math::Vec2I bearing;
            UInt32 advance;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<FontCharacter>::value);
        static_assert(IsCopyAssignable<FontCharacter>::value);
        static_assert(IsTriviallyCopyable<FontCharacter>::value);
        static_assert(IsMoveConstructible<FontCharacter>::value);
        static_assert(IsMoveAssignable<FontCharacter>::value);
        static_assert(IsTriviallyMoveConstructible<FontCharacter>::value);
        static_assert(IsTriviallyMoveAssignable<FontCharacter>::value);


        //! Description of a single character's vertex for rendering
        struct FontCharacterVertex
        {
            Math::Vec2F position;
            Math::Vec2F uv;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<FontCharacterVertex>::value);
        static_assert(IsCopyAssignable<FontCharacterVertex>::value);
        static_assert(IsTriviallyCopyable<FontCharacterVertex>::value);
        static_assert(IsMoveConstructible<FontCharacterVertex>::value);
        static_assert(IsMoveAssignable<FontCharacterVertex>::value);
        static_assert(IsTriviallyMoveConstructible<FontCharacterVertex>::value);
        static_assert(IsTriviallyMoveAssignable<FontCharacterVertex>::value);


        //! Font vertices with its corresponding bonding box in window coordinates
        struct FontVerticesBuffer
        {
            Vector<FontCharacterVertex> vertices;
            Math::Rect2F boundingBox;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<FontVerticesBuffer>::value);
        static_assert(IsCopyAssignable<FontVerticesBuffer>::value);
        static_assert(IsMoveConstructible<FontVerticesBuffer>::value);
        static_assert(IsMoveAssignable<FontVerticesBuffer>::value);
    }
}