#pragma once

#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Graphics/colors.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Properties description of a single glyph in a font
        struct Glyph
        {
            Math::Vec2F uvMin;
            Math::Vec2F uvMax;
            Math::Vec2I size;
            Math::Vec2I bearing;
            UInt32 advance;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<Glyph>::value);
        static_assert(IsCopyAssignable<Glyph>::value);
        static_assert(IsTriviallyCopyable<Glyph>::value);
        static_assert(IsMoveConstructible<Glyph>::value);
        static_assert(IsMoveAssignable<Glyph>::value);
        static_assert(IsTriviallyMoveConstructible<Glyph>::value);
        static_assert(IsTriviallyMoveAssignable<Glyph>::value);


        //! Description of a single glyph vertex for rendering
        struct GlyphVertex
        {
            Math::Vec2F position;
            Math::Vec2F uv;
            Colors::Color_8I color;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<GlyphVertex>::value);
        static_assert(IsCopyAssignable<GlyphVertex>::value);
        static_assert(IsTriviallyCopyable<GlyphVertex>::value);
        static_assert(IsMoveConstructible<GlyphVertex>::value);
        static_assert(IsMoveAssignable<GlyphVertex>::value);
        static_assert(IsTriviallyMoveConstructible<GlyphVertex>::value);
        static_assert(IsTriviallyMoveAssignable<GlyphVertex>::value);


        //! Metrics of a single glyph vertices buffer
        struct GlyphBufferMetrics
        {
            Math::Rect2F boundingBox;
            UInt32 lineCount = 1;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<GlyphBufferMetrics>::value);
        static_assert(IsCopyAssignable<GlyphBufferMetrics>::value);
        static_assert(IsTriviallyCopyable<GlyphBufferMetrics>::value);
        static_assert(IsMoveConstructible<GlyphBufferMetrics>::value);
        static_assert(IsMoveAssignable<GlyphBufferMetrics>::value);
        static_assert(IsTriviallyMoveConstructible<GlyphBufferMetrics>::value);
        static_assert(IsTriviallyMoveAssignable<GlyphBufferMetrics>::value);


        //! Glyph vertices buffer with its corresponding metrics
        struct GlyphBuffer
        {
            Vector<GlyphVertex> glyphsVertices;
            GlyphBufferMetrics metrics;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<GlyphBuffer>::value);
        static_assert(IsCopyAssignable<GlyphBuffer>::value);
        static_assert(IsMoveConstructible<GlyphBuffer>::value);
        static_assert(IsMoveAssignable<GlyphBuffer>::value);
    }
}