#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/pointers.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/nullability.h"
#include "Kmpleete/Graphics/graphics_base.h"
#include "Kmpleete/Graphics/graphics_surface.h"
#include "Kmpleete/Graphics/physical_device.h"
#include "Kmpleete/Graphics/logical_device.h"
#include "Kmpleete/Graphics/graphics_chain_handler.h"
#include "Kmpleete/Graphics/texture.h"
#include "Kmpleete/Assets/assets_interface.h"
#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    class Window;
    class SettingsDocument;


    namespace Graphics
    {
        class Image;


        //! Base class/factory for graphics backend - an object that should do necessary API initialization
        //! for graphics-related functions
        class KMP_API GraphicsBackend
        {
            KMP_DISABLE_COPY_MOVE(GraphicsBackend)

        protected:
            static constexpr auto SettingsEntryName = "GraphicsBackend";
            static constexpr auto MSAAsamplesStr = "MSAAsamples";
            static constexpr auto VSyncStr = "VSync";

            static constexpr StringID WindowViewportSID = 0ULL;

        public:
            KMP_NODISCARD static UPtr<GraphicsBackend> Create(Window& window);

        public:
            explicit GraphicsBackend(Window& window);
            virtual ~GraphicsBackend() = default;

            KMP_NODISCARD GraphicsBackendType GetType() const noexcept;
            KMP_NODISCARD const HashMap<StringID, Math::Rect2F>& GetViewports() const noexcept;
            KMP_NODISCARD const Math::Rect2F& GetViewport(const StringID& viewportSid = WindowViewportSID) const noexcept;
            void UpdateViewport(const StringID& viewportSid, const Math::Rect2F& viewport);

            KMP_NODISCARD virtual const GraphicsSurface& GetGraphicsSurface() const noexcept = 0;
            KMP_NODISCARD virtual const PhysicalDevice& GetPhysicalDevice() const noexcept = 0;
            KMP_NODISCARD virtual const LogicalDevice& GetLogicalDevice() const noexcept = 0;
            KMP_NODISCARD virtual LogicalDevice& GetLogicalDevice() noexcept = 0;

            KMP_NODISCARD virtual bool StartFrame(float frameTimestep) = 0;
            virtual void EndFrame() = 0;
            virtual void RecreateResources() = 0;

            KMP_NODISCARD virtual Nullable<Texture*> CreateTexture(const Filepath& filepath, Assets::TextureSubTypeMaskBits subTypeMask, bool flipVertically = false) const;
            KMP_NODISCARD virtual Nullable<Texture*> CreateTexture(const Image& image, Assets::TextureSubTypeMaskBits subTypeMask) const = 0;

            KMP_NODISCARD virtual UInt32 GetMultisampling() const = 0;
            virtual void SetMultisampling(UInt32 samples) = 0;

            KMP_NODISCARD virtual bool IsVSync() const = 0;
            virtual void SetVSync(bool vSync) = 0;

            virtual void SaveSettings(SettingsDocument& settings) const = 0;
            virtual void LoadSettings(SettingsDocument& settings) = 0;

        protected:
            Window& _window;
            UPtr<GraphicsChainHandler> _chainHandler;
            HashMap<StringID, Math::Rect2F> _viewports;
        };
        //--------------------------------------------------------------------------
    }
}