#pragma once

#include "Kmpleete/Base/kmpleete_api.h"
#include "Kmpleete/Base/type_traits.h"
#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    class Window;


    //! TODO: comments
    class KMP_API WindowCoordinate
    {
    public:
        enum class Mode
        {
            Framebuffer,
            NDC
        };

    public:
        WindowCoordinate() = default;
        WindowCoordinate(float x, float y, Mode mode) noexcept;
        WindowCoordinate(const Math::Vec2F& coordinate, Mode mode) noexcept;

        KMP_NODISCARD const Math::Vec2F& GetCoordinate() const noexcept;
        KMP_NODISCARD Mode GetMode() const noexcept;
        KMP_NODISCARD bool IsInFramebuffer() const noexcept;
        KMP_NODISCARD bool IsInNDC() const noexcept;

        WindowCoordinate& ToFramebuffer(const Window& window) noexcept;
        WindowCoordinate& ToNDC(const Window& window) noexcept;

    private:
        Math::Vec2F _coordinate;
        Mode _mode;
    };
    //--------------------------------------------------------------------------

    static_assert(IsCopyConstructible<WindowCoordinate>::value);
    static_assert(IsCopyAssignable<WindowCoordinate>::value);
    static_assert(IsTriviallyCopyable<WindowCoordinate>::value);
    static_assert(IsMoveConstructible<WindowCoordinate>::value);
    static_assert(IsMoveAssignable<WindowCoordinate>::value);
    static_assert(IsTriviallyMoveConstructible<WindowCoordinate>::value);
    static_assert(IsTriviallyMoveAssignable<WindowCoordinate>::value);
}