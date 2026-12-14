#include "Kmpleete/Window/window.h"
#include "Kmpleete/Core/assertion.h"
#include "Kmpleete/Core/settings_document.h"
#include "Kmpleete/Base/exception.h"
#include "Kmpleete/Log/log.h"


namespace Kmpleete
{
    static constexpr auto NameStr = "Name";
    static constexpr auto XStr = "X";
    static constexpr auto YStr = "Y";
    static constexpr auto WidthStr = "Width";
    static constexpr auto HeightStr = "Height";
    static constexpr auto WindowedWidthStr = "WindowedWidth";
    static constexpr auto WindowedHeightStr = "WindowedHeight";
    static constexpr auto ScreenModeStr = "ScreenMode";
    static constexpr auto UpdateContinuouslyStr = "UpdateContinuously";
    static constexpr auto AlwaysOnTopStr = "AlwaysOnTop";
    static constexpr auto ContentScale = "ContentScale";


    Window::Window(WindowSettings& settings, Graphics::GraphicsBackendType graphicsBackendType, WindowNativePlatformType nativePlatformType)
        : KMP_PROFILE_CONSTRUCTOR_START_BASE_CLASS()
          _settings(settings)
        , _graphicsBackendType(graphicsBackendType)
        , _nativePlatformType(nativePlatformType)
    {
        if (settings.name.empty())
        {
            KMP_LOG_ERROR("empty name");
            throw RuntimeError("Window: cannot create window with empty name");
        }

        KMP_PROFILE_CONSTRUCTOR_END()
    }
    //--------------------------------------------------------------------------

    const String& Window::GetName() const noexcept
    {
        return _settings.name;
    }
    //--------------------------------------------------------------------------

    Graphics::GraphicsBackendType Window::GetGraphicsBackendType() const noexcept
    {
        return _graphicsBackendType;
    }
    //--------------------------------------------------------------------------

    WindowNativePlatformType Window::GetNativePlatformType() const noexcept
    {
        return _nativePlatformType;
    }
    //--------------------------------------------------------------------------


    bool Window::IsWindowsWindow() const noexcept
    {
        return _nativePlatformType == WindowNativePlatformType::Win32;
    }
    //--------------------------------------------------------------------------

    bool Window::IsX11Window() const noexcept
    {
        return _nativePlatformType == WindowNativePlatformType::X11;
    }
    //--------------------------------------------------------------------------

    bool Window::IsWaylandWindow() const noexcept
    {
        return _nativePlatformType == WindowNativePlatformType::Wayland;
    }
    //--------------------------------------------------------------------------

    bool Window::IsCocoaWindow() const noexcept
    {
        return _nativePlatformType == WindowNativePlatformType::Cocoa;
    }
    //--------------------------------------------------------------------------


    const Math::Size2I& Window::GetSize() const noexcept
    {
        return _settings.size;
    }
    //--------------------------------------------------------------------------

    const Math::Size2I& Window::GetWindowedSize() const noexcept
    {
        return _settings.windowedSize;
    }
    //--------------------------------------------------------------------------

    const Math::Size2I& Window::GetFramebufferSize() const noexcept
    {
        return _settings.framebufferSize;
    }
    //--------------------------------------------------------------------------

    Math::Rect2F Window::GetViewport() const noexcept
    {
        return Math::Rect2F{
            { 0.0f, 0.0f }, 
            { _settings.framebufferSize.x, _settings.framebufferSize.y }
        };
    }
    //--------------------------------------------------------------------------


    Math::Point2F Window::ToNDC(float x, float y) const
    {
        const auto& framebufferSize = GetFramebufferSize();
        return Math::MappedPoint({ x, y }, 
            { 0.0f, 0.0f }, { float(framebufferSize.x), float(framebufferSize.y) }, 
            { -1.0f, -1.0f }, { 1.0f, 1.0f }
        );
    }
    //--------------------------------------------------------------------------

    Math::Point2F Window::FromNDC(float x, float y) const
    {
        const auto& framebufferSize = GetFramebufferSize();
        return Math::MappedPoint({ x, y },
            { -1.0f, -1.0f }, { 1.0f, 1.0f },
            { 0.0f, 0.0f }, { float(framebufferSize.x), float(framebufferSize.y) }
        );
    }
    //--------------------------------------------------------------------------


    bool Window::IsIconified() const noexcept
    {
        return _settings.iconified;
    }
    //--------------------------------------------------------------------------

    UInt32 Window::GetDPI() const noexcept
    {
        return _settings.dpi;
    }
    //--------------------------------------------------------------------------

    float Window::GetContentScale() const noexcept
    {
        return _settings.contentScale;
    }
    //--------------------------------------------------------------------------


    /*static*/
    String Window::ScreenModeToString(ScreenMode screenMode) noexcept KMP_PROFILING(ProfileLevelMinorVerbose)
    {
        switch (screenMode)
        {
        case ScreenMode::Fullscreen:
            return String(FullscreenModeStr);

        case ScreenMode::WindowedFullscreen:
            return String(WindowedFullscreenModeStr);

        case ScreenMode::Windowed:
            return String(WindowedModeStr);

        default:
        {
            KMP_LOG_WARN("unknown mode '{}'", int(screenMode));
            return String("Unknown");
        }
        }
    }}
    //--------------------------------------------------------------------------

    /*static*/
    Window::ScreenMode Window::StringToScreenMode(const String& screenModeStr) noexcept KMP_PROFILING(ProfileLevelMinorVerbose)
    {
        if (screenModeStr == FullscreenModeStr)
        {
            return Window::ScreenMode::Fullscreen;
        }
        else if (screenModeStr == WindowedFullscreenModeStr)
        {
            return Window::ScreenMode::WindowedFullscreen;
        }
        else if (screenModeStr == WindowedModeStr)
        {
            return Window::ScreenMode::Windowed;
        }
        else
        {
            KMP_LOG_WARN("unknown mode '{}', return Windowed as default", screenModeStr);
            return Window::ScreenMode::Windowed;
        }
    }}
    //--------------------------------------------------------------------------

    Window::ScreenMode Window::GetScreenMode() const noexcept
    {
        return _settings.screenMode;
    }
    //--------------------------------------------------------------------------


    bool Window::IsFullscreen() const noexcept
    {
        return _settings.IsFullscreen();
    }
    //--------------------------------------------------------------------------

    bool Window::IsWindowed() const noexcept
    {
        return _settings.IsWindowed();
    }
    //--------------------------------------------------------------------------

    bool Window::IsWindowedFullscreen() const noexcept
    {
        return _settings.IsWindowedFullscreen();
    }
    //--------------------------------------------------------------------------


    Window::CursorMode Window::GetCursorMode() const noexcept
    {
        return _settings.cursorMode;
    }
    //--------------------------------------------------------------------------

    const Math::Point2I& Window::GetCursorPosition() const noexcept
    {
        return _settings.cursorPosition;
    }
    //--------------------------------------------------------------------------


    void Window::SetUpdatedContinuously(bool updatedContinuously) noexcept
    {
        _settings.updateContinuously = updatedContinuously;
    }
    //--------------------------------------------------------------------------

    bool Window::IsUpdatedContinuously() const noexcept
    {
        return _settings.updateContinuously;
    }
    //--------------------------------------------------------------------------


    bool Window::IsAlwaysOnTop() const noexcept
    {
        return _settings.alwaysOnTop;
    }
    //--------------------------------------------------------------------------


    bool Window::WindowSettings::IsFullscreen() const noexcept
    {
        return screenMode == Window::ScreenMode::Fullscreen;
    }
    //--------------------------------------------------------------------------

    bool Window::WindowSettings::IsWindowed() const noexcept
    {
        return screenMode == Window::ScreenMode::Windowed;
    }
    //--------------------------------------------------------------------------

    bool Window::WindowSettings::IsWindowedFullscreen() const noexcept
    {
        return screenMode == Window::ScreenMode::WindowedFullscreen;
    }
    //--------------------------------------------------------------------------


    void Window::WindowSettings::SaveSettings(SettingsDocument& settings) const KMP_PROFILING(ProfileLevelImportant)
    {
        settings.SaveString(NameStr, name);
        settings.SaveInt(XStr, position.x);
        settings.SaveInt(YStr, position.y);
        settings.SaveInt(WidthStr, size.x);
        settings.SaveInt(HeightStr, size.y);
        settings.SaveInt(WindowedWidthStr, windowedSize.x);
        settings.SaveInt(WindowedHeightStr, windowedSize.y);
        settings.SaveString(ScreenModeStr, ScreenModeToString(screenMode));
        settings.SaveBool(UpdateContinuouslyStr, updateContinuously);
        settings.SaveBool(AlwaysOnTopStr, alwaysOnTop);
        settings.SaveDouble(ContentScale, contentScale);
    }}
    //--------------------------------------------------------------------------

    void Window::WindowSettings::LoadSettings(SettingsDocument& settings) KMP_PROFILING(ProfileLevelImportant)
    {
        name = settings.GetString(NameStr, "");
        position.x = settings.GetInt(XStr, DefaultX);
        position.y = settings.GetInt(YStr, DefaultY);
        size.x = settings.GetInt(WidthStr, DefaultWidth);
        size.y = settings.GetInt(HeightStr, DefaultHeight);
        windowedSize.x = settings.GetInt(WindowedWidthStr, DefaultWidth);
        windowedSize.y = settings.GetInt(WindowedHeightStr, DefaultHeight);
        screenMode = StringToScreenMode(settings.GetString(ScreenModeStr, WindowedModeStr));
        updateContinuously = settings.GetBool(UpdateContinuouslyStr, true);
        alwaysOnTop = settings.GetBool(AlwaysOnTopStr, false);
        contentScale = float(settings.GetDouble(ContentScale, 1.0));
    }}
    //--------------------------------------------------------------------------
}