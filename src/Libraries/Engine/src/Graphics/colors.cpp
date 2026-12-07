#include "Kmpleete/Graphics/colors.h"

#include <glm/glm.hpp>
#include <glm/gtc/color_space.hpp>


namespace Kmpleete
{
    namespace Graphics
    {
        namespace Colors
        {
            Color_32F ToSRGB(const Color_32F& rgbaLinear)
            {
                const auto rgb = Math::Vec3F(rgbaLinear);
                return Color_32F(glm::convertLinearToSRGB(rgb), rgbaLinear.a);
            }
            //--------------------------------------------------------------------------

            Color_32F ToLinear(const Color_32F& rgbaSRGB)
            {
                const auto rgb = Math::Vec3F(rgbaSRGB);
                return Color_32F(glm::convertSRGBToLinear(rgb), rgbaSRGB.a);
            }
            //--------------------------------------------------------------------------


            Color_8I ToSRGB(const Color_8I& rgbaLinear)
            {
                auto vectorizedColor = glm::unpackUnorm4x8(rgbaLinear);
                vectorizedColor = ToSRGB(vectorizedColor);
                return Color_8I(glm::packUnorm4x8(vectorizedColor));
            }
            //--------------------------------------------------------------------------

            Color_8I ToLinear(const Color_8I& rgbaSRGB)
            {
                auto vectorizedColor = glm::unpackUnorm4x8(rgbaSRGB);
                vectorizedColor = ToLinear(vectorizedColor);
                return Color_8I(glm::packUnorm4x8(vectorizedColor));
            }
            //--------------------------------------------------------------------------
        }
    }
}
