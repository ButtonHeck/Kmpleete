#include "Kmpleete/Window/window_coordinate.h"
#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Window/window.h"


namespace Kmpleete
{
    WindowCoordinate::WindowCoordinate(float x, float y, Mode mode) noexcept
        : WindowCoordinate({ x, y }, mode)
    {}
    //--------------------------------------------------------------------------

    WindowCoordinate::WindowCoordinate(const Math::Vec2F& coordinate, Mode mode) noexcept
        : _coordinate(coordinate)
        , _mode(mode)
    {}
    //--------------------------------------------------------------------------

    const Math::Vec2F& WindowCoordinate::GetCoordinate() const noexcept
    {
        return _coordinate;
    }
    //--------------------------------------------------------------------------

    WindowCoordinate::Mode WindowCoordinate::GetMode() const noexcept
    {
        return _mode;
    }
    //--------------------------------------------------------------------------

    bool WindowCoordinate::IsInFramebuffer() const noexcept
    {
        return _mode == Mode::Framebuffer;
    }
    //--------------------------------------------------------------------------

    bool WindowCoordinate::IsInNDC() const noexcept
    {
        return _mode == Mode::NDC;
    }
    //--------------------------------------------------------------------------

    WindowCoordinate& WindowCoordinate::ToFramebuffer(const Window& window) noexcept
    {
        if (IsInFramebuffer())
        {
            return *this;
        }

        _mode = Mode::Framebuffer;
        _coordinate = window.FromNDC(_coordinate.x, _coordinate.y);
        return *this;
    }
    //--------------------------------------------------------------------------

    WindowCoordinate& WindowCoordinate::ToNDC(const Window& window) noexcept
    {
        if (IsInNDC())
        {
            return *this;
        }

        _mode = Mode::NDC;
        _coordinate = window.ToNDC(_coordinate.x, _coordinate.y);
        return *this;
    }
    //--------------------------------------------------------------------------
}