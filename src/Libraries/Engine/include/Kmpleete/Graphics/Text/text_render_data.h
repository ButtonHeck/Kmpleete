#pragma once

#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Graphics/Text/text_buffer.h"
#include "Kmpleete/Graphics/Text/glyph.h"
#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    namespace Graphics
    {
        static constexpr auto MaxDynamicBuffersRenderCount = 64;
        static constexpr auto InvalidBufferTransformIndex = MaxDynamicBuffersRenderCount;


        //! Enumeration of possible render data state, if render data is in Valid state it does not
        //! need to be updated, BufferInvalid indicates that one or more of the renderable text buffer 
        //! vertices regions should be updated, Invalid indicates that the entire vertices buffer should
        //! be recreated (e.g. some text buffer vertices count has been changed)
        enum class RenderDataValidity
        {
            Valid,
            BufferInvalid,
            Invalid
        };
        //--------------------------------------------------------------------------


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
        struct StaticTextRenderData
        {
            HashSet<StringID> bufferSids;
            Map<TextBufferClusterParameters, TextRenderBufferRange> clustersRanges;
            Vector<GlyphVertex> vertices;
            HashMap<StringID, GlyphBufferMetrics> metrics;
            HashMap<StringID, TextRenderBufferRange> buffersRanges;

        private:
            friend class TextManager;

            RenderDataValidity _validity = RenderDataValidity::Valid;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<StaticTextRenderData>::value);
        static_assert(IsCopyAssignable<StaticTextRenderData>::value);
        static_assert(IsMoveConstructible<StaticTextRenderData>::value);
        static_assert(IsMoveAssignable<StaticTextRenderData>::value);


        //! Same as StaticTextRenderData for dynamic text rendering
        struct DynamicTextRenderData
        {
            StaticTextRenderData renderData;
            Array<Math::Mat4, MaxDynamicBuffersRenderCount> transforms;
            HashMap<StringID, UInt32> bufferTransformIndices;

            void SetTransformsToDefault()
            {
                transforms.fill(Math::IdentityMatrix);
            }

            DynamicTextRenderData()
                : renderData()
                , transforms()
                , bufferTransformIndices()
            {
                SetTransformsToDefault();
            }

        private:
            friend class TextManager;

            RenderDataValidity _validity = RenderDataValidity::Valid;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<DynamicTextRenderData>::value);
        static_assert(IsCopyAssignable<DynamicTextRenderData>::value);
        static_assert(IsMoveConstructible<DynamicTextRenderData>::value);
        static_assert(IsMoveAssignable<DynamicTextRenderData>::value);
    }
}