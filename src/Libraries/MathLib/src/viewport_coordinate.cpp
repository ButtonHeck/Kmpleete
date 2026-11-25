#include "Kmpleete/Math/viewport_coordinate.h"


namespace Kmpleete
{
    namespace Math
    {
        ViewportCoordinate::ViewportCoordinate(float x, float y, Mode mode) noexcept
            : ViewportCoordinate({ x, y }, mode)
        {}
        //--------------------------------------------------------------------------

        ViewportCoordinate::ViewportCoordinate(const Point2F& coordinate, Mode mode) noexcept
            : _coordinate(coordinate)
            , _mode(mode)
        {}
        //--------------------------------------------------------------------------

        bool ViewportCoordinate::operator==(const ViewportCoordinate& other) const noexcept
        {
            return _coordinate == other._coordinate &&
                   _mode == other._mode;
        }
        //--------------------------------------------------------------------------

        bool ViewportCoordinate::operator!=(const ViewportCoordinate& other) const noexcept
        {
            return not(*this == other);
        }
        //--------------------------------------------------------------------------

        const Point2F& ViewportCoordinate::GetCoordinate() const noexcept
        {
            return _coordinate;
        }
        //--------------------------------------------------------------------------

        ViewportCoordinate::Mode ViewportCoordinate::GetMode() const noexcept
        {
            return _mode;
        }
        //--------------------------------------------------------------------------

        bool ViewportCoordinate::IsInAbsolute() const noexcept
        {
            return _mode == Mode::Absolute;
        }
        //--------------------------------------------------------------------------

        bool ViewportCoordinate::IsInNDC() const noexcept
        {
            return _mode == Mode::NDC;
        }
        //--------------------------------------------------------------------------

        ViewportCoordinate& ViewportCoordinate::ToAbsolute(const Size2F& destination) noexcept
        {
            if (IsInAbsolute())
            {
                return *this;
            }

            _mode = Mode::Absolute;
            MapPoint(_coordinate, 
                { -1.0f, -1.0f }, { 1.0f, 1.0f }, 
                { 0.0f, 0.0f }, { destination.x, destination.y }
            );

            return *this;
        }
        //--------------------------------------------------------------------------

        ViewportCoordinate& ViewportCoordinate::ToNDC(const Size2F& source) noexcept
        {
            if (IsInNDC())
            {
                return *this;
            }

            _mode = Mode::NDC;
            MapPoint(_coordinate, 
                { 0.0f, 0.0f }, { source.x, source.y },
                { -1.0f, -1.0f }, { 1.0f, 1.0f }
            );

            return *this;
        }
        //--------------------------------------------------------------------------
    }
}