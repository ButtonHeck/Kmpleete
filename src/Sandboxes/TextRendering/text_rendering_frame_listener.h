#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Application/frame_listener.h"
#include "Kmpleete/Window/window.h"
#include "Kmpleete/Graphics/graphics_backend.h"
#include "Kmpleete/Graphics/Text/glyph.h"
#include "Kmpleete/Graphics/Text/text_manager.h"
#include "Kmpleete/ImGui/implementation.h"
#include "Kmpleete/Event/event_handler_guard.h"
#include "Kmpleete/Event/window_events.h"
#include "Kmpleete/Event/application_events.h"
#include "Kmpleete/Event/graphics_events.h"


namespace Kmpleete
{
    namespace Localization
    {
        class LocalizationManager;
    }

    namespace Assets
    {
        class AssetsManager;
    }

    namespace Graphics
    {
        class VulkanLogicalDevice;
        struct VulkanContext;
    }


    class TextRenderingFrameListener : public FrameListener
    {
        KMP_DISABLE_COPY_MOVE(TextRenderingFrameListener)

    public:
        TextRenderingFrameListener(FrameListenerManager& frameListenerManager, Window& mainWindow, Graphics::GraphicsBackend& graphicsBackend,
                                   Assets::AssetsManager& assetsManager, Localization::LocalizationManager& localizationManager, Graphics::TextManager& textManager);
        ~TextRenderingFrameListener() = default;

        void Update(float frameTimestep, bool applicationIsIconified) override;
        void Render() override;

    private:
        void _Initialize();
        void _InitializeUniformBuffers(Graphics::VulkanLogicalDevice& vulkanDevice);
        void _InitializePipeline(Graphics::VulkanLogicalDevice& vulkanDevice, const Graphics::VulkanContext& vulkanContext);
        void _InitializeImGui();

        void _RenderTexts();
        void _RenderImGui();

        bool _OnWindowContentScaleEvent(Events::WindowContentScaleEvent& event);
        bool _OnTextStaticRenderDataChangeEvent(Events::TextStaticRenderDataChangeEvent& event);
        bool _OnLocaleChangeEvent(Events::LocaleChangeEvent& event);

        void _FillDictionary();

        void _UpdateTextBuffer(bool create);
        void _CreateDynamicTextBuffer();
        void _GenerateTextVertices();

    private:
        Window& _mainWindow;
        Graphics::GraphicsBackend& _graphicsBackend;
        Assets::AssetsManager& _assetsManager;
        Localization::LocalizationManager& _localizationManager;
        Graphics::TextManager& _textManager;
        UPtr<ImGuiUtils::ImGuiImplementation> _imguiImpl;

        Events::EventHandlerGuard<Events::WindowContentScaleEvent> _windowContentScaleHandler;
        Events::EventHandlerGuard<Events::TextStaticRenderDataChangeEvent> _textStaticRenderDataChangeHandler;
        Events::EventHandlerGuard<Events::LocaleChangeEvent> _localeChangeHandler;
    };
    //--------------------------------------------------------------------------
}