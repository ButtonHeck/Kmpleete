#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/string_id.h"
#include "Kmpleete/Math/geometry.h"

#include <vulkan/vulkan.h>


namespace Kmpleete
{
    class Window;


    namespace Graphics
    {
        namespace VKUtils
        {
            //! Helper parameters struct for memory barrier insertion functions
            struct MemoryBarrierParameters
            {
                VkCommandBuffer cmdbuffer;
                VkImage image;
                VkAccessFlags srcAccessMask;
                VkAccessFlags dstAccessMask;
                VkImageLayout oldImageLayout;
                VkImageLayout newImageLayout;
                VkPipelineStageFlags srcStageMask;
                VkPipelineStageFlags dstStageMask;
                VkImageSubresourceRange subresourceRange;
            };
            //--------------------------------------------------------------------------


            //! Helper parameters struct for copy buffers regions
            struct BufferCopyParameters
            {
                StringID destinationBufferSid;
                VkDeviceSize srcOffset;
                VkDeviceSize dstOffset;
                VkDeviceSize size;
            };
            //--------------------------------------------------------------------------

            //! Helper parameters struct for copy buffers regions, where each subsequent
            //! srcOffset is based on sizes of previous regions
            struct BufferCopyAdjacentParameters
            {
                StringID destinationBufferSid;
                VkDeviceSize dstOffset;
                VkDeviceSize size;
            };
            //--------------------------------------------------------------------------


            KMP_API void InsertImageMemoryBarrier(const MemoryBarrierParameters& barrierParameters);

            KMP_NODISCARD KMP_API VkImageViewType ImageTypeToViewType(VkImageType imageType, bool array = false) noexcept;

            KMP_NODISCARD KMP_API VkExtent3D Extent2Dto3D(const VkExtent2D& extent, UInt32 depth = 1);
            KMP_NODISCARD KMP_API VkExtent2D Extent3Dto2D(const VkExtent3D& extent);

            KMP_NODISCARD KMP_API VkViewport CreateViewport(const Window& window, float x = 0.0f, float y = 0.0f, float minDepth = 0.0f, float maxDepth = 1.0f) noexcept;
            KMP_NODISCARD KMP_API VkViewport CreateViewport(const Math::Rect2F& rect, float minDepth = 0.0f, float maxDepth = 1.0f) noexcept;
        }
    }
}


inline bool operator==(const VkExtent2D& extentA, const VkExtent2D& extentB)
{
    return extentA.width == extentB.width &&
           extentA.height == extentB.height;
}
//--------------------------------------------------------------------------

inline bool operator==(const VkExtent3D& extentA, const VkExtent3D& extentB)
{
    return extentA.width == extentB.width &&
           extentA.height == extentB.height &&
           extentA.depth == extentB.depth;
}
//--------------------------------------------------------------------------