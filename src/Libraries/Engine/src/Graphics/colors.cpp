#include "Kmpleete/Graphics/colors.h"

#include <glm/glm.hpp>
#include <glm/gtc/color_space.hpp>


namespace Kmpleete
{
    namespace Graphics
    {
        namespace Colors
        {
            Color ToSRGB(const Color& rgbaLinear)
            {
                const auto rgb = Math::Vec3F(rgbaLinear);
                return Color(glm::convertLinearToSRGB(rgb), rgbaLinear.a);
            }
            //--------------------------------------------------------------------------

            Color ToLinear(const Color& rgbaSRGB)
            {
                const auto rgb = Math::Vec3F(rgbaSRGB);
                return Color(glm::convertSRGBToLinear(rgb), rgbaSRGB.a);
            }
            //--------------------------------------------------------------------------


            Color8I ToSRGB(const Color8I& rgbaLinear)
            {
                auto vectorizedColor = glm::unpackUnorm4x8(rgbaLinear);
                vectorizedColor = ToSRGB(vectorizedColor);
                return Color8I(glm::packUnorm4x8(vectorizedColor));
            }
            //--------------------------------------------------------------------------

            Color8I ToLinear(const Color8I& rgbaSRGB)
            {
                auto vectorizedColor = glm::unpackUnorm4x8(rgbaSRGB);
                vectorizedColor = ToLinear(vectorizedColor);
                return Color8I(glm::packUnorm4x8(vectorizedColor));
            }
            //--------------------------------------------------------------------------
        }
    }
}
