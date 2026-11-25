#include "Kmpleete/Application/window_application.h"
#include "Kmpleete/Application/application_context.h"
#include "Kmpleete/Internal/default_window_icon_data.h"
#include "Kmpleete/Base/named_bool.h"
#include "Kmpleete/Window/window.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Utils/function_utils.h"
#include "Kmpleete/Utils/string_utils.h"
#include "Kmpleete/Math/math.h"
#include "Kmpleete/Filesystem/filesystem.h"
#include "Kmpleete/Event/key_events.h"
#include "Kmpleete/Event/window_events.h"
#include "Kmpleete/Log/log.h"

#include <thread>


namespace Kmpleete
{
    static constexpr auto SettingsEntryName = "WindowApplication";
    static constexpr auto IconifiedFPSStr = "IconifiedFPS";
    static constexpr auto GraphicsBackendTypeStr = "GraphicsBackendType";
    static constexpr auto IconifiedFPSMin = UInt32(10);
    static constexpr auto IconifiedFPSMax = UInt32(60);


    WindowApplication::WindowApplication(const WindowApplicationParameters& parameters)
        : Application(parameters.applicationParameters)
          KMP_PROFILE_CONSTRUCTOR_START_DERIVED_CLASS()
        , _windowBackend(nullptr)
        , _graphicsBackend(nullptr)
        , _inputManager(nullptr)
        , _assetsManager(nullptr)
        , _frameListenerManager(nullptr)
        , _textManager(nullptr)
        , _frameClock()
        , _iconifiedFPS(IconifiedFPSMin)
        , _graphicsBackendType(Graphics::GraphicsBackendType::Vulkan)
        , _resizing(false)
    {
        _Initialize(parameters);

        KMP_PROFILE_CONSTRUCTOR_END()
    }
    //--------------------------------------------------------------------------

    WindowApplication::~WindowApplication() KMP_PROFILING(ProfileLevelAlways)
    {
        _Finalize();
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::Run()
    {
        KMP_ASSERT(not _running && _windowBackend);
        KMP_LOG_INFO_RAW("'{}' main loop started...", ApplicationContext::GetApplicationName());

        _running = true;

        auto& mainWindow = _windowBackend->GetMainWindow();

        while (_running)
        {
            if (_RunFrameIteration(mainWindow) == FrameIterationResult::Exit)
            {
                break;
            }
        }

        KMP_LOG_INFO_RAW("'{}' main loop finished", ApplicationContext::GetApplicationName());
    }
    //--------------------------------------------------------------------------

    bool WindowApplication::ConfirmExit()
    {
        return true;
    }
    //--------------------------------------------------------------------------

    void WindowApplication::OnEvent(Events::Event& event) KMP_PROFILING(ProfileLevelImportantVerbose)
    {
        KMP_ASSERT(_inputManager && _frameListenerManager);

        _OnEventInternal(event);

        _inputManager->ProcessInputEvents(event);
        _frameListenerManager->_DispatchEventToFrameListeners(event);
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_Initialize(const WindowApplicationParameters& parameters)
    {
        const auto settings = _settingsManager->GetSettingsDocument(SettingsEntryName);
        if (not settings)
        {
            KMP_LOG_WARN("failed to get settings entry");
        }

        if (settings.has_value())
        {
            _LoadSettings(*settings);
        }

        _windowBackend = WindowBackend::Create(_graphicsBackendType);
        KMP_ASSERT(_windowBackend);
        if (settings.has_value())
        {
            _LoadWindowBackendSettings(*settings);
        }

        auto& mainWindow = _windowBackend->CreateMainWindow();
        mainWindow.SetIcon(defaultWindowIcon);
        mainWindow.SetResizable(parameters.resizable);
        mainWindow.SetEventCallback(KMP_BIND(WindowApplication::OnEvent));

        _graphicsBackend = Graphics::GraphicsBackend::Create(mainWindow);
        KMP_ASSERT(_graphicsBackend);
        if (settings.has_value())
        {
            _LoadGraphicsBackendSettings(*settings);
        }

        _inputManager = CreateUPtr<Input::InputManager>();
        KMP_ASSERT(_inputManager);

        _assetsManager = CreateUPtr<Assets::AssetsManager>(ApplicationContext::GetApplicationDataPath(), *_graphicsBackend.get());
        KMP_ASSERT(_assetsManager);

        _frameListenerManager = CreateUPtr<FrameListenerManager>();
        KMP_ASSERT(_frameListenerManager);

        _textManager = CreateUPtr<Graphics::TextManager>(_assetsManager->GetFontAssetManager(), *_localizationManager.get(), _graphicsBackend->GetViewports());
        KMP_ASSERT(_textManager);
        _textManager->SetScale(mainWindow.GetContentScale());

#if defined KMP_PROFILE
        _inputManager->MapInputToCallback({ Input::Code::Key_F11, { Input::ButtonPressedValue, Input::Modifier::Alt } }, "switch_profiler_activity"_sid, []() {
            const auto isProfilerActive = Profiler::Get().IsActive();
            Profiler::Get().SetActive(not isProfilerActive);
        });
#endif

        _frameClock.Mark();
    }
    //--------------------------------------------------------------------------

    void WindowApplication::_Finalize()
    {
        KMP_ASSERT(_textManager && _frameListenerManager && _assetsManager && _inputManager && _graphicsBackend && _windowBackend);

        _SaveSettings();

        _textManager.reset();
        _frameListenerManager.reset();
        _assetsManager.reset();
        _inputManager.reset();
        _graphicsBackend.reset();
        _windowBackend.reset();
    }
    //--------------------------------------------------------------------------


    WindowApplication::FrameIterationResult WindowApplication::_RunFrameIteration(Window& window) KMP_PROFILING(ProfileLevelAlways)
    {
        KMP_ASSERT(_frameListenerManager && _graphicsBackend && _assetsManager && _textManager);

        const auto frameTimestep = Math::Clamp(_frameClock.Mark(), 0.0f, 100.0f);

        auto result = _RunFrameIterationStart(window, frameTimestep);
        if (result != FrameIterationResult::Continue)
        {
            return result;
        }

        result = _RunFrameIterationUpdate(window, frameTimestep);
        if (result != FrameIterationResult::Continue)
        {
            return result;
        }

        result = _RunFrameIterationRender(window, frameTimestep);
        if (result != FrameIterationResult::Continue)
        {
            return result;
        }

        result = _RunFrameIterationPostUpdate();
        if (result != FrameIterationResult::Continue)
        {
            return result;
        }

        return FrameIterationResult::Continue;
    }}
    //--------------------------------------------------------------------------

    WindowApplication::FrameIterationResult WindowApplication::_RunFrameIterationStart(Window& window, float frameTimestep) KMP_PROFILING(ProfileLevelImportant)
    {
        _ProcessEvents(window, frameTimestep);

        if (_resizing)
        {
            KMP_LOG_INFO("handling window resize...");
            _resizing = false;
            _graphicsBackend->RecreateResources();
            _textManager->Update("forced"_true);
            _frameListenerManager->_DispatchQueuedEventsToFrameListeners();
        }

        if (window.ShouldClose())
        {
            if (ConfirmExit())
            {
                _running = false;
                return FrameIterationResult::Exit;
            }
            else
            {
                window.SetShouldClose(false);
            }
        }

        return FrameIterationResult::Continue;
    }}
    //--------------------------------------------------------------------------

    WindowApplication::FrameIterationResult WindowApplication::_RunFrameIterationUpdate(Window& window, float frameTimestep) KMP_PROFILING(ProfileLevelImportant)
    {
        _frameListenerManager->_UpdateFrameListeners(frameTimestep, window.IsIconified());

        return FrameIterationResult::Continue;
    }}
    //--------------------------------------------------------------------------

    WindowApplication::FrameIterationResult WindowApplication::_RunFrameIterationRender(Window& window, float frameTimestep) KMP_PROFILING(ProfileLevelImportant)
    {
        if (window.IsIconified())
        {
            _frameListenerManager->_ProcessFrameListenersCommands();
            _IconifiedSleep();
        }
        else
        {
            if (not _graphicsBackend->StartFrame(frameTimestep))
            {
                _graphicsBackend->RecreateResources();
                return FrameIterationResult::Restart;
            }

            _frameListenerManager->_RenderFrameListeners();
            _frameListenerManager->_ProcessFrameListenersCommands();
            _graphicsBackend->EndFrame();
        }

        return FrameIterationResult::Continue;
    }}
    //--------------------------------------------------------------------------

    WindowApplication::FrameIterationResult WindowApplication::_RunFrameIterationPostUpdate() KMP_PROFILING(ProfileLevelImportant)
    {
        if (_localizationManager->ProcessLocaleChangeRequest(Localization::LocalizationManager::RequestPasskey{}))
        {
            const auto& newLocale = _localizationManager->GetLocaleSID();
            _assetsManager->ProcessLocaleChange(newLocale);
            _textManager->ProcessLocaleChange(newLocale);
            _frameListenerManager->_DispatchQueuedEventsToFrameListeners();
        }

        _textManager->Update();

        return FrameIterationResult::Continue;
    }}
    //--------------------------------------------------------------------------


    void WindowApplication::_ProcessEvents(Window& window, float frameTimestep) KMP_PROFILING(ProfileLevelImportant)
    {
        KMP_ASSERT(_inputManager && _frameListenerManager);

        _inputManager->ResetMouseMove();
        _inputManager->UpdateTimerActions(frameTimestep);

        window.FetchEvents();

        _inputManager->PropagateActionEvents();
        _frameListenerManager->_DispatchQueuedEventsToFrameListeners();
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_OnEventInternal(Events::Event& event) KMP_PROFILING(ProfileLevelImportantVerbose)
    {
        KMP_ASSERT(_textManager);

        if (event.GetTypeID() == Events::WindowFramebufferResizeEventTypeID)
        {
            _resizing = true;
        }
        else if (event.GetTypeID() == Events::WindowContentScaleEventTypeID)
        {
            const auto& contentScaleEvent = dynamic_cast<Events::WindowContentScaleEvent&>(event);
            _textManager->SetScale(contentScaleEvent.GetScale());
        }
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_IconifiedSleep() KMP_PROFILING(ProfileLevelMinor)
    {
        KMP_ASSERT(_iconifiedFPS > 0.0f);

        const auto iconifiedSleepTimeMs = 1000.0f / float(_iconifiedFPS);
        const auto elapsedTimeThisFrame = _frameClock.Peek();

        if (elapsedTimeThisFrame < iconifiedSleepTimeMs)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(UInt32(iconifiedSleepTimeMs - elapsedTimeThisFrame)));
        }
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_SaveSettings() const KMP_PROFILING(ProfileLevelImportant)
    {
        KMP_ASSERT(_settingsManager && _windowBackend && _graphicsBackend);

        auto settings = _settingsManager->PutSettingsDocument(SettingsEntryName);
        if (not settings)
        {
            KMP_LOG_WARN("failed to create settings entry");
            return;
        }

        settings.value().get().SaveUInt(IconifiedFPSStr, _iconifiedFPS);
        settings.value().get().SaveString(GraphicsBackendTypeStr, Graphics::GraphicsBackendTypeToString(_graphicsBackendType));
        
        _windowBackend->SaveSettings(*settings);
        _graphicsBackend->SaveSettings(*settings);
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_LoadWindowBackendSettings(SettingsDocument& settingsDocument) KMP_PROFILING(ProfileLevelImportant)
    {
        KMP_ASSERT(_windowBackend);

        _windowBackend->LoadSettings(settingsDocument);
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_LoadGraphicsBackendSettings(SettingsDocument& settingsDocument) KMP_PROFILING(ProfileLevelImportant)
    {
        KMP_ASSERT(_graphicsBackend);

        _graphicsBackend->LoadSettings(settingsDocument);
    }}
    //--------------------------------------------------------------------------

    void WindowApplication::_LoadSettings(SettingsDocument& settingsDocument) KMP_PROFILING(ProfileLevelImportant)
    {
        _iconifiedFPS = settingsDocument.GetUInt(IconifiedFPSStr, IconifiedFPSMin);
        if (_iconifiedFPS < IconifiedFPSMin || _iconifiedFPS > IconifiedFPSMax)
        {
            KMP_LOG_WARN("iconified FPS ({} from settings) required to be in range from {} to {}, value will be clamped", _iconifiedFPS, IconifiedFPSMin, IconifiedFPSMax);
            _iconifiedFPS = Math::Clamp(_iconifiedFPS, IconifiedFPSMin, IconifiedFPSMax);
        }

        _graphicsBackendType = Graphics::StringToGraphicsBackendType(settingsDocument.GetString(GraphicsBackendTypeStr, Graphics::DefaultAPIStr));
    }}
    //--------------------------------------------------------------------------
}
