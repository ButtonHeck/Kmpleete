#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/nullability.h"
#include "Kmpleete/Base/pointers.h"
#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Base/functional.h"
#include "Kmpleete/Window/window_native_platform_type.h"
#include "Kmpleete/Event/event.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Graphics/graphics_base.h"
#include "Kmpleete/Profile/profiler.h"


namespace Kmpleete
{
    class WindowCursor;
    class SettingsDocument;

    namespace Graphics
    {
        class Image;
    }


    //! Base class for application window. Communication with the application is
    //! done via callback mechanism. Each WindowApplication-derived class may assume
    //! that it has an already created window named "Main".
    class KMP_API Window
    {
        KMP_PROFILE_CONSTRUCTOR_DECLARE()
        KMP_DISABLE_COPY_MOVE(Window)

    public:
        using EventCallbackFn = Function<void(Events::Event&)>;

    public:
        enum class ScreenMode
        {
            Fullscreen,
            WindowedFullscreen,
            Windowed
        };

        static constexpr auto FullscreenModeStr = "Fullscreen";
        static constexpr auto WindowedFullscreenModeStr = "WindowedFullscreen";
        static constexpr auto WindowedModeStr = "Windowed";

        KMP_NODISCARD static String ScreenModeToString(ScreenMode screenMode) noexcept;
        KMP_NODISCARD static ScreenMode StringToScreenMode(const String& screenModeStr) noexcept;

        enum class CursorMode
        {
            Default,
            Hidden,
            Disabled
        };

        struct WindowSettings
        {
            static constexpr auto DefaultX = 100;
            static constexpr auto DefaultY = 100;
            static constexpr auto DefaultWidth = 1920;
            static constexpr auto DefaultHeight = 1080;

            KMP_NODISCARD bool IsFullscreen() const noexcept;
            KMP_NODISCARD bool IsWindowed() const noexcept;
            KMP_NODISCARD bool IsWindowedFullscreen() const noexcept;

            void SaveSettings(SettingsDocument& settings) const;
            void LoadSettings(SettingsDocument& settings);

            // Serializable

            String name = "";
            Math::Point2I position = Math::Point2I(DefaultX, DefaultY);
            Math::Size2I size = Math::Size2I(DefaultWidth, DefaultHeight);
            Math::Size2I windowedSize = Math::Size2I(DefaultWidth, DefaultHeight);
            ScreenMode screenMode = ScreenMode::Windowed;
            bool updateContinuously = true;
            bool alwaysOnTop = false;
            float contentScale = 1.0f;

            // Non-serializable

            CursorMode cursorMode = CursorMode::Default;
            Math::Point2I cursorPosition = Math::Point2I(0, 0);
            UInt32 dpi = 96;
            bool iconified = false;
            Math::Size2I framebufferSize = Math::Size2I(DefaultWidth, DefaultHeight);
        };
        //--------------------------------------------------------------------------

    public:
        Window(WindowSettings& settings, Graphics::GraphicsBackendType graphicsBackendType, WindowNativePlatformType nativePlatformType);
        virtual ~Window() = default;

        KMP_NODISCARD const String& GetName() const noexcept;
        KMP_NODISCARD Graphics::GraphicsBackendType GetGraphicsBackendType() const noexcept;

        KMP_NODISCARD WindowNativePlatformType GetNativePlatformType() const noexcept;
        KMP_NODISCARD bool IsWindowsWindow() const noexcept;
        KMP_NODISCARD bool IsX11Window() const noexcept;
        KMP_NODISCARD bool IsWaylandWindow() const noexcept;
        KMP_NODISCARD bool IsCocoaWindow() const noexcept;

        KMP_NODISCARD const Math::Size2I& GetSize() const noexcept;
        KMP_NODISCARD const Math::Size2I& GetWindowedSize() const noexcept;
        KMP_NODISCARD const Math::Size2I& GetFramebufferSize() const noexcept;
        KMP_NODISCARD Math::Rect2F GetViewport() const noexcept;

        KMP_NODISCARD Math::Point2F ToNDC(float x, float y) const;
        KMP_NODISCARD Math::Point2F FromNDC(float x, float y) const;

        KMP_NODISCARD bool IsIconified() const noexcept;
        KMP_NODISCARD UInt32 GetDPI() const noexcept;
        KMP_NODISCARD float GetContentScale() const noexcept;

        KMP_NODISCARD virtual float GetWindowAspectRatio() const = 0;
        KMP_NODISCARD virtual float GetWindowFramebufferAspectRatio() const = 0;
        KMP_NODISCARD virtual Math::Size2F GetFramebufferSizeToWindowSizeRatio() const = 0;

        virtual void SetTitle(const char* title) = 0;
        virtual void SetIcon(const Graphics::Image& image) = 0;
        virtual void SetSizeLimits(const Math::Size2I& minSize, const Math::Size2I& maxSize) = 0;

        virtual void SetPosition(int x, int y) = 0;
        KMP_NODISCARD virtual Math::Point2I GetPosition() const = 0;
        virtual void PositionAtCurrentScreenCenter() = 0;

        virtual void SetShouldClose(bool close) = 0;
        KMP_NODISCARD virtual bool ShouldClose() const = 0;

        virtual void SetScreenMode(ScreenMode mode) = 0;
        KMP_NODISCARD ScreenMode GetScreenMode() const noexcept;

        KMP_NODISCARD bool IsFullscreen() const noexcept;
        KMP_NODISCARD bool IsWindowed() const noexcept;
        KMP_NODISCARD bool IsWindowedFullscreen() const noexcept;

        virtual void SetCursor(const WindowCursor& cursor) const = 0;
        virtual void SetCursorMode(CursorMode cursorMode) = 0;
        KMP_NODISCARD CursorMode GetCursorMode() const noexcept;
        KMP_NODISCARD const Math::Point2I& GetCursorPosition() const noexcept;

        void SetUpdatedContinuously(bool updatedContinuously) noexcept;
        KMP_NODISCARD bool IsUpdatedContinuously() const noexcept;

        virtual void SetResizable(bool resizable) = 0;
        KMP_NODISCARD virtual bool IsResizable() const = 0;

        virtual void SetDecorated(bool decorated) = 0;
        KMP_NODISCARD virtual bool IsDecorated() const = 0;

        virtual void SetAlwaysOnTop(bool alwaysOnTop) = 0;
        KMP_NODISCARD bool IsAlwaysOnTop() const noexcept;

        virtual void FetchEvents() = 0;
        virtual void SwapBuffers() const = 0;
        virtual void SetEventCallback(const EventCallbackFn& callback) = 0;

        KMP_NODISCARD virtual NonNull<void*> GetImplPointer() const noexcept = 0;

    protected:
        WindowSettings& _settings;
        Graphics::GraphicsBackendType _graphicsBackendType;
        const WindowNativePlatformType _nativePlatformType;
    };
    //--------------------------------------------------------------------------
}