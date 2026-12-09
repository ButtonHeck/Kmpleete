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


        //! Metrics of a single text buffer
        struct TextVerticesBufferMetrics
        {
            Math::Rect2F boundingBox;
            UInt32 lineCount = 1;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextVerticesBufferMetrics>::value);
        static_assert(IsCopyAssignable<TextVerticesBufferMetrics>::value);
        static_assert(IsTriviallyCopyable<TextVerticesBufferMetrics>::value);
        static_assert(IsMoveConstructible<TextVerticesBufferMetrics>::value);
        static_assert(IsMoveAssignable<TextVerticesBufferMetrics>::value);
        static_assert(IsTriviallyMoveConstructible<TextVerticesBufferMetrics>::value);
        static_assert(IsTriviallyMoveAssignable<TextVerticesBufferMetrics>::value);


        //! Font vertices with its corresponding metrics
        struct TextVerticesBuffer
        {
            Vector<TextCharacterVertex> vertices;
            TextVerticesBufferMetrics metrics;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextVerticesBuffer>::value);
        static_assert(IsCopyAssignable<TextVerticesBuffer>::value);
        static_assert(IsMoveConstructible<TextVerticesBuffer>::value);
        static_assert(IsMoveAssignable<TextVerticesBuffer>::value);
    }
}