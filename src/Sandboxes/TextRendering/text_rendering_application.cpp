#include "text_rendering_application.h"

#include "Kmpleete/Application/application_context.h"


namespace Kmpleete
{
    TextRenderingApplication::TextRenderingApplication(const WindowApplicationParameters& parameters)
        : WindowApplication(parameters)
        , _mainWindow(_windowBackend->GetMainWindow())
        , _mainFrameListener(nullptr)
    {
        _Initialize();
    }
    //--------------------------------------------------------------------------

    TextRenderingApplication::~TextRenderingApplication()
    {
        _Finalize();
    }
    //--------------------------------------------------------------------------

    void TextRenderingApplication::_Initialize()
    {
        _mainWindow.SetTitle(ApplicationContext::GetApplicationName().c_str());
        _mainWindow.SetSizeLimits(Math::Size2I{ 1366, 768 }, Math::Size2I{});

        _localizationManager->AddMessagesDomain(KMP_TR_DOMAIN_TEXT_RENDERING);
        if (not _assetsManager->LoadAssetFile("text_rendering_assets.kmpdata"))
        {
            KMP_LOG_ERROR("failed to load assets");
        }

        _mainFrameListener.reset(new TextRenderingFrameListener(*_frameListenerManager.get(), _mainWindow, *_graphicsBackend.get(), 
                                                                *_assetsManager.get(), *_localizationManager.get(), *_textManager.get()));
    }
    //--------------------------------------------------------------------------

    void TextRenderingApplication::_Finalize()
    {
        _mainFrameListener.reset();
    }
    //--------------------------------------------------------------------------
}