#pragma once

#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Graphics/Text/glyph.h"


namespace Kmpleete
{
    namespace Graphics
    {
        //! Vertices buffer data required during draw calls
        struct TextRenderBufferRange
        {
            UInt32 vertexCount = 0;
            UInt32 vertexOffset = 0;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextRenderBufferRange>::value);
        static_assert(IsCopyAssignable<TextRenderBufferRange>::value);
        static_assert(IsTriviallyCopyable<TextRenderBufferRange>::value);
        static_assert(IsMoveConstructible<TextRenderBufferRange>::value);
        static_assert(IsMoveAssignable<TextRenderBufferRange>::value);
        static_assert(IsTriviallyMoveConstructible<TextRenderBufferRange>::value);
        static_assert(IsTriviallyMoveAssignable<TextRenderBufferRange>::value);


        //! Necessary information for text rendering, each time the "_dirty" flag is set (e.g. some
        //! text was flagged to be rendered or some renderable text's parameters were changed)
        //! TextManager updates data of this struct
        //! @see TextManager
        struct TextRenderData
        {
            HashSet<StringID> bufferSids;
            Map<TextBufferClusterParameters, TextRenderBufferRange> clustersRanges;
            Vector<GlyphVertex> vertices;
            HashMap<StringID, GlyphBufferMetrics> metrics;
            HashMap<StringID, TextRenderBufferRange> buffersRanges;

        private:
            friend class TextManager;

            enum class Validity
            {
                Valid,
                BufferInvalid,
                Invalid
            };

            Validity _validity = Validity::Valid;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<TextRenderData>::value);
        static_assert(IsCopyAssignable<TextRenderData>::value);
        static_assert(IsMoveConstructible<TextRenderData>::value);
        static_assert(IsMoveAssignable<TextRenderData>::value);
    }
}