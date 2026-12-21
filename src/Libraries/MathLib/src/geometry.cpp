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


        Mat4 GetViewportTransformNDCToPixels(const Size2F& viewportSize)
        {
            return glm::scale(Math::IdentityMatrix, Vec3F{ viewportSize.x * 0.5f, viewportSize.y * 0.5f, 1.0f }) *
                   glm::translate(Math::IdentityMatrix, Vec3F{ 1.0f, 1.0f, 0.0f });
        }
        //--------------------------------------------------------------------------

        Mat4 GetViewportTransformPixelsToNDC(const Size2F& viewportSize)
        {
            return glm::translate(Math::IdentityMatrix, Math::Vec3F{ -1.0f, -1.0f, 0.0f }) *
                   glm::scale(Math::IdentityMatrix, Math::Vec3F{ 2.0f / viewportSize.x, 2.0f / viewportSize.y, 1.0f });
        }
        //--------------------------------------------------------------------------

        Mat4 Get2DTextRotationTransform(const Size2F& viewportSize, const Point2F& rotationPoint, float rotationDegrees)
        {
            Math::Mat4 rotation = glm::translate(Math::IdentityMatrix, Math::Vec3F{ rotationPoint, 0.0f });
            rotation = glm::rotate(rotation, glm::radians(float(rotationDegrees)), UnitVectorZ);
            rotation = glm::translate(rotation, Math::Vec3F{ -rotationPoint, 0.0f });

            const auto ndcToPixels = Math::GetViewportTransformNDCToPixels(viewportSize);
            const auto pixelsToNdc = Math::GetViewportTransformPixelsToNDC(viewportSize);
            return pixelsToNdc * rotation * ndcToPixels;
        }
        //--------------------------------------------------------------------------
    }
}