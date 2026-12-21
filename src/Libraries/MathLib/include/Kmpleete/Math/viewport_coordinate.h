#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    namespace Math
    {
        //! Coordinate of a point within a viewport that can be expressed either in absolute
        //! pixels (Mode::Absolute) or in normalized device coordinates (Mode::NDC), ranging
        //! from ViewportCoordinate::MinNDC to ViewportCoordinate::MaxNDC. Provides conversion
        //! between the two representations: ToAbsolute maps the coordinate into pixel space
        //! using the destination viewport size, while ToNDC maps it back using the source one.
        //! @see geometry.h
        class KMP_API ViewportCoordinate
        {
        public:
            static constexpr auto MinNDC = Point2F{ -1.0f, -1.0f };
            static constexpr auto MaxNDC = Point2F{ 1.0f, 1.0f };

            enum class Mode
            {
                Absolute,
                NDC
            };

        public:
            ViewportCoordinate() = default;
            ViewportCoordinate(float x, float y, Mode mode) noexcept;
            ViewportCoordinate(const Point2F& coordinate, Mode mode) noexcept;

            KMP_NODISCARD bool operator==(const ViewportCoordinate& other) const noexcept;
            KMP_NODISCARD bool operator!=(const ViewportCoordinate& other) const noexcept;

            KMP_NODISCARD const Point2F& GetCoordinate() const noexcept;
            KMP_NODISCARD Mode GetMode() const noexcept;
            KMP_NODISCARD bool IsInAbsolute() const noexcept;
            KMP_NODISCARD bool IsInNDC() const noexcept;

            ViewportCoordinate& ToAbsolute(const Size2F& destination) noexcept;
            ViewportCoordinate& ToNDC(const Size2F& source) noexcept;

        private:
            Point2F _coordinate;
            Mode _mode;
        };
        //--------------------------------------------------------------------------

        static_assert(IsCopyConstructible<ViewportCoordinate>::value);
        static_assert(IsCopyAssignable<ViewportCoordinate>::value);
        static_assert(IsTriviallyCopyable<ViewportCoordinate>::value);
        static_assert(IsMoveConstructible<ViewportCoordinate>::value);
        static_assert(IsMoveAssignable<ViewportCoordinate>::value);
        static_assert(IsTriviallyMoveConstructible<ViewportCoordinate>::value);
        static_assert(IsTriviallyMoveAssignable<ViewportCoordinate>::value);
    }
}