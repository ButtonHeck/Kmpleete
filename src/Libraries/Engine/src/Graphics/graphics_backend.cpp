#include "Kmpleete/Graphics/graphics_backend.h"
#include "Kmpleete/Graphics/image.h"
#include "Kmpleete/Graphics/Vulkan/Core/vulkan_graphics_backend.h"
#include "Kmpleete/Window/window.h"
#include "Kmpleete/Base/exception.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Log/log.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    namespace Graphics
    {
        /*static*/
        UPtr<GraphicsBackend> GraphicsBackend::Create(Window& window) KMP_PROFILING(ProfileLevelAlways)
        {
            const auto graphicsBackendType = window.GetGraphicsBackendType();

            switch (graphicsBackendType)
            {
            case GraphicsBackendType::Vulkan:
                return CreateUPtr<VulkanGraphicsBackend>(window);
            default:
                KMP_LOG_ERROR("cannot create graphics backend instance for graphics backend '{}'", GraphicsBackendTypeToString(graphicsBackendType));
                return nullptr;
            }
        }}
        //--------------------------------------------------------------------------

        GraphicsBackend::GraphicsBackend(Window& window)
            : _window(window)
            , _chainHandler(CreateUPtr<GraphicsChainHandler>())
        {
            const auto [iterator, hasEmplaced] = _viewports.emplace(WindowViewportSID, _window.GetViewport());
            KMP_ASSERT(hasEmplaced);
        }
        //--------------------------------------------------------------------------

        GraphicsBackendType GraphicsBackend::GetType() const noexcept
        {
            return _window.GetGraphicsBackendType();
        }
        //--------------------------------------------------------------------------

        const HashMap<StringID, Math::Rect2F>& GraphicsBackend::GetViewports() const noexcept
        {
            return _viewports;
        }
        //--------------------------------------------------------------------------

        const Math::Rect2F& GraphicsBackend::GetViewport(const StringID& viewportSid) const noexcept
        {
            KMP_ASSERT(_viewports.contains(WindowViewportSID));

            const auto viewportIter = _viewports.find(viewportSid);
            if (viewportIter != _viewports.cend())
            {
                return viewportIter->second;
            }

            return _viewports.at(WindowViewportSID);
        }
        //--------------------------------------------------------------------------

        void GraphicsBackend::UpdateViewport(const StringID& viewportSid, const Math::Rect2F& viewport)
        {
            if (viewportSid == WindowViewportSID)
            {
                KMP_LOG_WARN("window viewport manual update is forbidden");
                return;
            }

            if (_viewports.contains(viewportSid))
            {
                _viewports[viewportSid] = viewport;
            }
            else
            {
                const auto [iterator, hasEmplaced] = _viewports.emplace(viewportSid, viewport);
                if (not hasEmplaced)
                {
                    KMP_LOG_ERROR("failed to add new viewport '{}'", viewportSid);
                }
            }
        }
        //--------------------------------------------------------------------------

        Nullable<Texture*> GraphicsBackend::CreateTexture(const Filepath& filepath, Assets::TextureSubTypeMaskBits subTypeMask, bool flipVertically /*= false*/) const KMP_PROFILING(ProfileLevelAlways)
        {
            try
            {
                Image image(filepath, flipVertically);
                return CreateTexture(image, subTypeMask);
            }
            catch (const Exception&)
            {
                KMP_LOG_ERROR("failed to create texture '{}'", filepath);
            }

            return nullptr;
        }}
        //--------------------------------------------------------------------------
    }
}