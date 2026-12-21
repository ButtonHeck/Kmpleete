#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/type_traits.h"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>


namespace Kmpleete
{
    //! Definitions of commonly used geometric primitives backed by the GLM library structs/functions
    namespace Math
    {
        using Vec2I = glm::ivec2;
        using Vec2F = glm::vec2;

        using Vec3I = glm::ivec3;
        using Vec3F = glm::vec3;

        using Vec4I = glm::ivec4;
        using Vec4F = glm::vec4;

        using Point2I = Vec2I;
        using Point2F = Vec2F;

        using Point3I = Vec3I;
        using Point3F = Vec3F;

        using Point4I = Vec4I;
        using Point4F = Vec4F;

        using Size2I = Vec2I;
        using Size2F = Vec2F;

        using Size3I = Vec3I;
        using Size3F = Vec3F;
        //--------------------------------------------------------------------------

        static constexpr Vec3F UnitVectorX =        Vec3F{  1.0f,  0.0f,  0.0f };
        static constexpr Vec3F UnitVectorMinusX =   Vec3F{ -1.0f,  0.0f,  0.0f };
        static constexpr Vec3F UnitVectorY =        Vec3F{  0.0f,  1.0f,  0.0f };
        static constexpr Vec3F UnitVectorMinusY =   Vec3F{  0.0f, -1.0f,  0.0f };
        static constexpr Vec3F UnitVectorZ =        Vec3F{  0.0f,  0.0f,  1.0f };
        static constexpr Vec3F UnitVectorMinusZ =   Vec3F{  0.0f,  0.0f, -1.0f };

    
        //! Two-dimensional rectangle defined by a position vector and a size vector,
        //! underlying primitive type (integral or float) should match for those vectors.
        template<class PositionType, class SizeType>
        requires (Either<
                    Both<
                        Same<PositionType, Point2I>, 
                        Same<SizeType, Size2I>>,
                    Both<
                        Same<PositionType, Point2F>, 
                        Same<SizeType, Size2F>>
                 >::value)
        struct Rect2
        {
            Rect2() = default;
            Rect2(const PositionType& position, const SizeType& size) noexcept
                : position(position)
                , size(size)
            {}

            KMP_NODISCARD PositionType GetCenter() const noexcept
            {
                return position + size / static_cast<decltype(size.x)>(2);
            }

            KMP_NODISCARD bool ContainsPoint(const PositionType& point, const typename PositionType::value_type& offset = typename PositionType::value_type()) const noexcept
            {
                const auto [minX, maxX] = std::minmax({ position.x, position.x + size.x });
                const auto [minY, maxY] = std::minmax({ position.y, position.y + size.y });

                return (point.x >= minX - offset) && (point.x <= maxX + offset) &&
                       (point.y >= minY - offset) && (point.y <= maxY + offset);
            }

            KMP_NODISCARD bool operator==(const Rect2& other) const noexcept
            {
                return position == other.position && size == other.size;
            }

            KMP_NODISCARD bool operator!=(const Rect2& other) const noexcept
            {
                return not(*this == other);
            }

            PositionType position;
            SizeType size;
        };
        //--------------------------------------------------------------------------


        //! Three-dimensional rectangle defined by a position vector and a size vector,
        //! underlying primitive type (integral or float) should match for those vectors.
        template<class PositionType, class SizeType>
        requires (Either<
                    Both<
                        Same<PositionType, Point3I>, 
                        Same<SizeType, Size3I>>,
                    Both<
                        Same<PositionType, Point3F>, 
                        Same<SizeType, Size3F>>
                 >::value)
        struct Rect3
        {
            Rect3() = default;
            Rect3(const PositionType& position, const SizeType& size) noexcept
                : position(position)
                , size(size)
            {}

            KMP_NODISCARD PositionType GetCenter() const noexcept
            {
                return position + size / static_cast<decltype(size.x)>(2);
            }

            KMP_NODISCARD bool ContainsPoint(const PositionType& point, const typename PositionType::value_type& offset = typename PositionType::value_type()) const noexcept
            {
                const auto [minX, maxX] = std::minmax({ position.x, position.x + size.x });
                const auto [minY, maxY] = std::minmax({ position.y, position.y + size.y });
                const auto [minZ, maxZ] = std::minmax({ position.z, position.z + size.z });

                return (point.x >= minX - offset) && (point.x <= maxX + offset) &&
                       (point.y >= minY - offset) && (point.y <= maxY + offset) &&
                       (point.z >= minZ - offset) && (point.z <= maxZ + offset);
            }

            KMP_NODISCARD bool operator==(const Rect3& other) const noexcept
            {
                return position == other.position && size == other.size;
            }

            KMP_NODISCARD bool operator!=(const Rect3& other) const noexcept
            {
                return not(*this == other);
            }

            PositionType position;
            SizeType size;
        };
        //--------------------------------------------------------------------------


        using Rect2I = Rect2<Point2I, Size2I>;
        using Rect2F = Rect2<Point2F, Size2F>;

        using Rect3I = Rect3<Point3I, Size3I>;
        using Rect3F = Rect3<Point3F, Size3F>;
        //--------------------------------------------------------------------------


        using Mat3 = glm::mat3;
        using Mat4 = glm::mat4;
        //--------------------------------------------------------------------------

        static constexpr Mat4 IdentityMatrix = Mat4(1.0f);


        KMP_API void MapPoint(Point2F& point, const Point2F& fromMin, const Point2F& fromMax, const Point2F& toMin, const Point2F& toMax, bool clamp = false);
        KMP_NODISCARD KMP_API Point2F MappedPoint(const Point2F& point, const Point2F& fromMin, const Point2F& fromMax, const Point2F& toMin, const Point2F& toMax, bool clamp = false);

        KMP_NODISCARD KMP_API Mat4 GetViewportTransformNDCToPixels(const Size2F& viewportSize);
        KMP_NODISCARD KMP_API Mat4 GetViewportTransformPixelsToNDC(const Size2F& viewportSize);
        KMP_NODISCARD KMP_API Mat4 Get2DTextRotationTransform(const Size2F& viewportSize, const Point2F& rotationPoint, float rotationDegrees);
    }
}