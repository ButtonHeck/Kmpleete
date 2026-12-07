#pragma once

#include "Kmpleete/Base/types_aliases.h"
#include "Kmpleete/Math/geometry.h"


namespace Kmpleete
{
    namespace Graphics
    {
        namespace Colors
        {
            using Color_32F = Math::Vec4F;

            //                                                R     G     B     A
            static constexpr auto Red_32F =         Color_32F(1.0f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red90_32F =       Color_32F(0.9f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red80_32F =       Color_32F(0.8f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red70_32F =       Color_32F(0.7f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red60_32F =       Color_32F(0.6f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red50_32F =       Color_32F(0.5f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red40_32F =       Color_32F(0.4f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red30_32F =       Color_32F(0.3f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red20_32F =       Color_32F(0.2f, 0.0f, 0.0f, 1.0f);
            static constexpr auto Red10_32F =       Color_32F(0.1f, 0.0f, 0.0f, 1.0f);

            static constexpr auto Green_32F =       Color_32F(0.0f, 1.0f, 0.0f, 1.0f);
            static constexpr auto Green90_32F =     Color_32F(0.0f, 0.9f, 0.0f, 1.0f);
            static constexpr auto Green80_32F =     Color_32F(0.0f, 0.8f, 0.0f, 1.0f);
            static constexpr auto Green70_32F =     Color_32F(0.0f, 0.7f, 0.0f, 1.0f);
            static constexpr auto Green60_32F =     Color_32F(0.0f, 0.6f, 0.0f, 1.0f);
            static constexpr auto Green50_32F =     Color_32F(0.0f, 0.5f, 0.0f, 1.0f);
            static constexpr auto Green40_32F =     Color_32F(0.0f, 0.4f, 0.0f, 1.0f);
            static constexpr auto Green30_32F =     Color_32F(0.0f, 0.3f, 0.0f, 1.0f);
            static constexpr auto Green20_32F =     Color_32F(0.0f, 0.2f, 0.0f, 1.0f);
            static constexpr auto Green10_32F =     Color_32F(0.0f, 0.1f, 0.0f, 1.0f);

            static constexpr auto Blue_32F =        Color_32F(0.0f, 0.0f, 1.0f, 1.0f);
            static constexpr auto Blue90_32F =      Color_32F(0.0f, 0.0f, 0.9f, 1.0f);
            static constexpr auto Blue80_32F =      Color_32F(0.0f, 0.0f, 0.8f, 1.0f);
            static constexpr auto Blue70_32F =      Color_32F(0.0f, 0.0f, 0.7f, 1.0f);
            static constexpr auto Blue60_32F =      Color_32F(0.0f, 0.0f, 0.6f, 1.0f);
            static constexpr auto Blue50_32F =      Color_32F(0.0f, 0.0f, 0.5f, 1.0f);
            static constexpr auto Blue40_32F =      Color_32F(0.0f, 0.0f, 0.4f, 1.0f);
            static constexpr auto Blue30_32F =      Color_32F(0.0f, 0.0f, 0.3f, 1.0f);
            static constexpr auto Blue20_32F =      Color_32F(0.0f, 0.0f, 0.2f, 1.0f);
            static constexpr auto Blue10_32F =      Color_32F(0.0f, 0.0f, 0.1f, 1.0f);

            static constexpr auto Cyan_32F =        Color_32F(0.0f, 1.0f, 1.0f, 1.0f);
            static constexpr auto Cyan90_32F =      Color_32F(0.0f, 0.9f, 0.9f, 1.0f);
            static constexpr auto Cyan80_32F =      Color_32F(0.0f, 0.8f, 0.8f, 1.0f);
            static constexpr auto Cyan70_32F =      Color_32F(0.0f, 0.7f, 0.7f, 1.0f);
            static constexpr auto Cyan60_32F =      Color_32F(0.0f, 0.6f, 0.6f, 1.0f);
            static constexpr auto Cyan50_32F =      Color_32F(0.0f, 0.5f, 0.5f, 1.0f);
            static constexpr auto Cyan40_32F =      Color_32F(0.0f, 0.4f, 0.4f, 1.0f);
            static constexpr auto Cyan30_32F =      Color_32F(0.0f, 0.3f, 0.3f, 1.0f);
            static constexpr auto Cyan20_32F =      Color_32F(0.0f, 0.2f, 0.2f, 1.0f);
            static constexpr auto Cyan10_32F =      Color_32F(0.0f, 0.1f, 0.1f, 1.0f);

            static constexpr auto Magenta_32F =     Color_32F(1.0f, 0.0f, 1.0f, 1.0f);
            static constexpr auto Magenta90_32F =   Color_32F(0.9f, 0.0f, 0.9f, 1.0f);
            static constexpr auto Magenta80_32F =   Color_32F(0.8f, 0.0f, 0.8f, 1.0f);
            static constexpr auto Magenta70_32F =   Color_32F(0.7f, 0.0f, 0.7f, 1.0f);
            static constexpr auto Magenta60_32F =   Color_32F(0.6f, 0.0f, 0.6f, 1.0f);
            static constexpr auto Magenta50_32F =   Color_32F(0.5f, 0.0f, 0.5f, 1.0f);
            static constexpr auto Magenta40_32F =   Color_32F(0.4f, 0.0f, 0.4f, 1.0f);
            static constexpr auto Magenta30_32F =   Color_32F(0.3f, 0.0f, 0.3f, 1.0f);
            static constexpr auto Magenta20_32F =   Color_32F(0.2f, 0.0f, 0.2f, 1.0f);
            static constexpr auto Magenta10_32F =   Color_32F(0.1f, 0.0f, 0.1f, 1.0f);

            static constexpr auto Yellow_32F =      Color_32F(1.0f, 1.0f, 0.0f, 1.0f);
            static constexpr auto Yellow90_32F =    Color_32F(0.9f, 0.9f, 0.0f, 1.0f);
            static constexpr auto Yellow80_32F =    Color_32F(0.8f, 0.8f, 0.0f, 1.0f);
            static constexpr auto Yellow70_32F =    Color_32F(0.7f, 0.7f, 0.0f, 1.0f);
            static constexpr auto Yellow60_32F =    Color_32F(0.6f, 0.6f, 0.0f, 1.0f);
            static constexpr auto Yellow50_32F =    Color_32F(0.5f, 0.5f, 0.0f, 1.0f);
            static constexpr auto Yellow40_32F =    Color_32F(0.4f, 0.4f, 0.0f, 1.0f);
            static constexpr auto Yellow30_32F =    Color_32F(0.3f, 0.3f, 0.0f, 1.0f);
            static constexpr auto Yellow20_32F =    Color_32F(0.2f, 0.2f, 0.0f, 1.0f);
            static constexpr auto Yellow10_32F =    Color_32F(0.1f, 0.1f, 0.0f, 1.0f);

            static constexpr auto White_32F =       Color_32F(1.0f, 1.0f, 1.0f, 1.0f);
            static constexpr auto Grey90_32F =      Color_32F(0.9f, 0.9f, 0.9f, 1.0f);
            static constexpr auto Grey80_32F =      Color_32F(0.8f, 0.8f, 0.8f, 1.0f);
            static constexpr auto Grey70_32F =      Color_32F(0.7f, 0.7f, 0.7f, 1.0f);
            static constexpr auto Grey60_32F =      Color_32F(0.6f, 0.6f, 0.6f, 1.0f);
            static constexpr auto Grey50_32F =      Color_32F(0.5f, 0.5f, 0.5f, 1.0f);
            static constexpr auto Grey40_32F =      Color_32F(0.4f, 0.4f, 0.4f, 1.0f);
            static constexpr auto Grey30_32F =      Color_32F(0.3f, 0.3f, 0.3f, 1.0f);
            static constexpr auto Grey20_32F =      Color_32F(0.2f, 0.2f, 0.2f, 1.0f);
            static constexpr auto Grey10_32F =      Color_32F(0.1f, 0.1f, 0.1f, 1.0f);
            static constexpr auto Black_32F =       Color_32F(0.0f, 0.0f, 0.0f, 1.0f);


            KMP_NODISCARD KMP_API Color_32F ToSRGB(const Color_32F& rgbaLinear);
            KMP_NODISCARD KMP_API Color_32F ToLinear(const Color_32F& rgbaSRGB);


            using Color_8I = UInt32;

            KMP_NODISCARD constexpr inline Color_8I ToColor_8I(UInt8 r, UInt8 g, UInt8 b, UInt8 a = 255)
            {
                return (Color_8I(r) << 0) |
                       (Color_8I(g) << 8) |
                       (Color_8I(b) << 16) |
                       (Color_8I(a) << 24);
            }

            KMP_NODISCARD constexpr inline Color_8I FloatsToColor_8I(float r, float g, float b, float a = 1.0f)
            {
                return ToColor_8I(UInt8(r * 255), UInt8(g * 255), UInt8(b * 255), UInt8(a * 255));
            }

            KMP_NODISCARD constexpr inline Color_8I ToColor_8I(const Color_32F& color32)
            {
                return FloatsToColor_8I(color32.r, color32.g, color32.b, color32.a);
            }

            static constexpr auto Red_8I =          ToColor_8I(255, 0,      0,      255);
            static constexpr auto Red90_8I =        ToColor_8I(229, 0,      0,      255);
            static constexpr auto Red80_8I =        ToColor_8I(204, 0,      0,      255);
            static constexpr auto Red70_8I =        ToColor_8I(178, 0,      0,      255);
            static constexpr auto Red60_8I =        ToColor_8I(153, 0,      0,      255);
            static constexpr auto Red50_8I =        ToColor_8I(127, 0,      0,      255);
            static constexpr auto Red40_8I =        ToColor_8I(102, 0,      0,      255);
            static constexpr auto Red30_8I =        ToColor_8I(76,  0,      0,      255);
            static constexpr auto Red20_8I =        ToColor_8I(51,  0,      0,      255);
            static constexpr auto Red10_8I =        ToColor_8I(25,  0,      0,      255);

            static constexpr auto Green_8I =        ToColor_8I(0,   255,    0,      255);
            static constexpr auto Green90_8I =      ToColor_8I(0,   229,    0,      255);
            static constexpr auto Green80_8I =      ToColor_8I(0,   204,    0,      255);
            static constexpr auto Green70_8I =      ToColor_8I(0,   178,    0,      255);
            static constexpr auto Green60_8I =      ToColor_8I(0,   153,    0,      255);
            static constexpr auto Green50_8I =      ToColor_8I(0,   127,    0,      255);
            static constexpr auto Green40_8I =      ToColor_8I(0,   102,    0,      255);
            static constexpr auto Green30_8I =      ToColor_8I(0,   76,     0,      255);
            static constexpr auto Green20_8I =      ToColor_8I(0,   51,     0,      255);
            static constexpr auto Green10_8I =      ToColor_8I(0,   25,     0,      255);

            static constexpr auto Blue_8I =         ToColor_8I(0,   0,      255,    255);
            static constexpr auto Blue90_8I =       ToColor_8I(0,   0,      229,    255);
            static constexpr auto Blue80_8I =       ToColor_8I(0,   0,      204,    255);
            static constexpr auto Blue70_8I =       ToColor_8I(0,   0,      178,    255);
            static constexpr auto Blue60_8I =       ToColor_8I(0,   0,      153,    255);
            static constexpr auto Blue50_8I =       ToColor_8I(0,   0,      127,    255);
            static constexpr auto Blue40_8I =       ToColor_8I(0,   0,      102,    255);
            static constexpr auto Blue30_8I =       ToColor_8I(0,   0,      76,     255);
            static constexpr auto Blue20_8I =       ToColor_8I(0,   0,      51,     255);
            static constexpr auto Blue10_8I =       ToColor_8I(0,   0,      25,     255);

            static constexpr auto Cyan_8I =         ToColor_8I(0,   255,    255,    255);
            static constexpr auto Cyan90_8I =       ToColor_8I(0,   229,    229,    255);
            static constexpr auto Cyan80_8I =       ToColor_8I(0,   204,    204,    255);
            static constexpr auto Cyan70_8I =       ToColor_8I(0,   178,    178,    255);
            static constexpr auto Cyan60_8I =       ToColor_8I(0,   153,    153,    255);
            static constexpr auto Cyan50_8I =       ToColor_8I(0,   127,    127,    255);
            static constexpr auto Cyan40_8I =       ToColor_8I(0,   102,    102,    255);
            static constexpr auto Cyan30_8I =       ToColor_8I(0,   76,     76,     255);
            static constexpr auto Cyan20_8I =       ToColor_8I(0,   51,     51,     255);
            static constexpr auto Cyan10_8I =       ToColor_8I(0,   25,     25,     255);

            static constexpr auto Magenta_8I =      ToColor_8I(255, 0,      255,    255);
            static constexpr auto Magenta90_8I =    ToColor_8I(229, 0,      229,    255);
            static constexpr auto Magenta80_8I =    ToColor_8I(204, 0,      204,    255);
            static constexpr auto Magenta70_8I =    ToColor_8I(178, 0,      178,    255);
            static constexpr auto Magenta60_8I =    ToColor_8I(153, 0,      153,    255);
            static constexpr auto Magenta50_8I =    ToColor_8I(127, 0,      127,    255);
            static constexpr auto Magenta40_8I =    ToColor_8I(102, 0,      102,    255);
            static constexpr auto Magenta30_8I =    ToColor_8I(76,  0,      76,     255);
            static constexpr auto Magenta20_8I =    ToColor_8I(51,  0,      51,     255);
            static constexpr auto Magenta10_8I =    ToColor_8I(25,  0,      25,     255);

            static constexpr auto Yellow_8I =       ToColor_8I(255, 255,    0,      255);
            static constexpr auto Yellow90_8I =     ToColor_8I(229, 229,    0,      255);
            static constexpr auto Yellow80_8I =     ToColor_8I(204, 204,    0,      255);
            static constexpr auto Yellow70_8I =     ToColor_8I(178, 178,    0,      255);
            static constexpr auto Yellow60_8I =     ToColor_8I(153, 153,    0,      255);
            static constexpr auto Yellow50_8I =     ToColor_8I(127, 127,    0,      255);
            static constexpr auto Yellow40_8I =     ToColor_8I(102, 102,    0,      255);
            static constexpr auto Yellow30_8I =     ToColor_8I(76,  76,     0,      255);
            static constexpr auto Yellow20_8I =     ToColor_8I(51,  51,     0,      255);
            static constexpr auto Yellow10_8I =     ToColor_8I(25,  25,     0,      255);

            static constexpr auto White_8I =        ToColor_8I(255, 255,    255,    255);
            static constexpr auto Grey90_8I =       ToColor_8I(229, 229,    229,    255);
            static constexpr auto Grey80_8I =       ToColor_8I(204, 204,    204,    255);
            static constexpr auto Grey70_8I =       ToColor_8I(178, 178,    178,    255);
            static constexpr auto Grey60_8I =       ToColor_8I(153, 153,    153,    255);
            static constexpr auto Grey50_8I =       ToColor_8I(127, 127,    127,    255);
            static constexpr auto Grey40_8I =       ToColor_8I(102, 102,    102,    255);
            static constexpr auto Grey30_8I =       ToColor_8I(76,  76,     76,     255);
            static constexpr auto Grey20_8I =       ToColor_8I(51,  51,     51,     255);
            static constexpr auto Grey10_8I =       ToColor_8I(25,  25,     25,     255);
            static constexpr auto Black_8I =        ToColor_8I(0,   0,      0,      255);

            KMP_NODISCARD KMP_API Color_8I ToSRGB(const Color_8I& rgbaLinear);
            KMP_NODISCARD KMP_API Color_8I ToLinear(const Color_8I& rgbaSRGB);
        }
    }
}