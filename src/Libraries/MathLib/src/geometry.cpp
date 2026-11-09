#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    namespace Math
    {
        Vec2F ToNDC(float px, float py, const Vec2F& framebufferSize)
        {
            if (framebufferSize.x == 0.0f || framebufferSize.y == 0.0f)
            {
                return Vec2F();
            }

            return Vec2F((px / framebufferSize.x) * 2.0f - 1.0f, (py / framebufferSize.y) * 2.0f - 1.0f);
        }
        //--------------------------------------------------------------------------

        Vec2F FromNDC(float nx, float ny, const Vec2F& framebufferSize)
        {
            if (framebufferSize.x == 0.0f || framebufferSize.y == 0.0f)
            {
                return Vec2F();
            }

            return Vec2F((nx + 1.0f) / 2.0f * framebufferSize.x, (ny + 1.0f) / 2.0f * framebufferSize.y);
        }
        //--------------------------------------------------------------------------
    }
}