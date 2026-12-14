#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Math/math.h"


namespace Kmpleete
{
    namespace Math
    {
        void MapPoint(Point2F& point, const Point2F& fromMin, const Point2F& fromMax, const Point2F& toMin, const Point2F& toMax, bool clamp /*= false*/)
        {
            point.x = MapValue(point.x, fromMin.x, fromMax.x, toMin.x, toMax.x, clamp);
            point.y = MapValue(point.y, fromMin.y, fromMax.y, toMin.y, toMax.y, clamp);
        }
        //--------------------------------------------------------------------------

        Point2F MappedPoint(const Point2F& point, const Point2F& fromMin, const Point2F& fromMax, const Point2F& toMin, const Point2F& toMax, bool clamp /*= false*/)
        {
            return Point2F{
                MapValue(point.x, fromMin.x, fromMax.x, toMin.x, toMax.x, clamp),
                MapValue(point.y, fromMin.y, fromMax.y, toMin.y, toMax.y, clamp)
            };
        }
        //--------------------------------------------------------------------------
    }
}