#include "Kmpleete/Graphics/Vulkan/Utils/function_utils.h"
#include "Kmpleete/Graphics/Vulkan/Utils/initializers.h"
#include "Kmpleete/Graphics/Vulkan/Utils/bits_aliases.h"
#include "Kmpleete/Window/window.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    namespace Graphics
    {
        using namespace VKBits;


        namespace VKUtils
        {
            void InsertImageMemoryBarrier(const MemoryBarrierParameters& barrierParameters) KMP_PROFILING(ProfileLevelImportant)
            {
                auto imageMemoryBarrier = InitVkImageMemoryBarrier();
                imageMemoryBarrier.srcAccessMask = barrierParameters.srcAccessMask;
                imageMemoryBarrier.dstAccessMask = barrierParameters.dstAccessMask;
                imageMemoryBarrier.oldLayout = barrierParameters.oldImageLayout;
                imageMemoryBarrier.newLayout = barrierParameters.newImageLayout;
                imageMemoryBarrier.image = barrierParameters.image;
                imageMemoryBarrier.subresourceRange = barrierParameters.subresourceRange;

                vkCmdPipelineBarrier(
                    barrierParameters.cmdbuffer,
                    barrierParameters.srcStageMask,
                    barrierParameters.dstStageMask,
                    0,
                    0, nullptr,
                    0, nullptr,
                    1, &imageMemoryBarrier);
            }}
            //--------------------------------------------------------------------------

            VkImageViewType ImageTypeToViewType(VkImageType imageType, bool array /*= false*/) noexcept
            {
                switch (imageType)
                {
                case VK_Image_1D:
                    return array ? VK_ImageView_1DArray : VK_ImageView_1D;
                case VK_Image_2D:
                    return array ? VK_ImageView_2DArray : VK_ImageView_2D;
                case VK_Image_3D:
                    return VK_ImageView_3D;
                default:
                    break;
                }

                return VK_ImageView_2D;
            }
            //--------------------------------------------------------------------------

            VkExtent3D Extent2Dto3D(const VkExtent2D& extent, UInt32 depth /*= 1*/)
            {
                return VkExtent3D{
                    .width = extent.width,
                    .height = extent.height,
                    .depth = depth
                };
            }
            //--------------------------------------------------------------------------

            VkExtent2D Extent3Dto2D(const VkExtent3D& extent)
            {
                return VkExtent2D{
                    .width = extent.width,
                    .height = extent.height
                };
            }
            //--------------------------------------------------------------------------

            VkViewport CreateViewport(const Window& window, float x /*= 0.0f*/, float y /*= 0.0f*/, float minDepth /*= 0.0f*/, float maxDepth /*= 1.0f*/) noexcept
            {
                const auto& windowFramebufferSize = window.GetFramebufferSize();

                return VkViewport{
                    .x = x,
                    .y = y,
                    .width = float(windowFramebufferSize.x),
                    .height = float(windowFramebufferSize.y),
                    .minDepth = minDepth,
                    .maxDepth = maxDepth
                };
            }
            //--------------------------------------------------------------------------

            VkViewport CreateViewport(const Math::Rect2F& rect, float minDepth /*= 0.0f*/, float maxDepth /*= 1.0f*/) noexcept
            {
                return VkViewport{
                    .x = rect.position.x,
                    .y = rect.position.y,
                    .width = rect.size.x,
                    .height = rect.size.y,
                    .minDepth = minDepth,
                    .maxDepth = maxDepth
                };
            }
            //--------------------------------------------------------------------------
        }
    }
}