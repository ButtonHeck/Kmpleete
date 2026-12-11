#pragma once

#include "Kmpleete/Base/type_traits.h"


namespace Kmpleete
{
    namespace Graphics
    {
        enum class TextWrapping
        {
            ByChar,
            ByWord
        };

        //! Helper struct to store constraints of a text buffer
        struct TextBufferConstraints
        {
            float normalizedWidthConstraint;
            TextWrapping textWrapping = TextWrapping::ByChar; //TODO: make ByWord default
            UInt32 maxLineCount = 0;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextBufferConstraints>::value);
        static_assert(IsCopyAssignable<TextBufferConstraints>::value);
        static_assert(IsTriviallyCopyable<TextBufferConstraints>::value);
        static_assert(IsMoveConstructible<TextBufferConstraints>::value);
        static_assert(IsMoveAssignable<TextBufferConstraints>::value);
        static_assert(IsTriviallyMoveConstructible<TextBufferConstraints>::value);
        static_assert(IsTriviallyMoveAssignable<TextBufferConstraints>::value);

        static constexpr auto NoConstraints = TextBufferConstraints{ 
            .normalizedWidthConstraint = 0.0f, 
            .textWrapping = TextWrapping::ByChar,
            .maxLineCount = 0
        };
    }
}