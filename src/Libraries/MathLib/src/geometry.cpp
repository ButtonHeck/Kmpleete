#include "Kmpleete/Math/geometry.h"
#include "Kmpleete/Math/math.h"


namespace Kmpleete
{
    namespace Math
    {
        void MapPoint(Vec2F& point, const Vec2F& fromMin, const Vec2F& fromMax, const Vec2F& toMin, const Vec2F& toMax, bool clamp /*= false*/)
        {
            point.x = MapValue(point.x, fromMin.x, fromMax.x, toMin.x, toMax.x, clamp);
            point.y = MapValue(point.y, fromMin.y, fromMax.y, toMin.y, toMax.y, clamp);
        }
        //--------------------------------------------------------------------------

        Vec2F MappedPoint(const Vec2F& point, const Vec2F& fromMin, const Vec2F& fromMax, const Vec2F& toMin, const Vec2F& toMax, bool clamp /*= false*/)
        {
            return Vec2F{
                MapValue(point.x, fromMin.x, fromMax.x, toMin.x, toMax.x, clamp),
                MapValue(point.y, fromMin.y, fromMax.y, toMin.y, toMax.y, clamp)
            };
        }
        //--------------------------------------------------------------------------
    }
}