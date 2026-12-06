#pragma once

#include <cstdint>

namespace blit
{

struct Color 
{
    uint8_t r,g,b,a;

    constexpr static Color rgb(uint8_t r, uint8_t g, uint8_t b)
    {
        return Color{r, g, b, 255};
    }
    constexpr static Color rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        return Color{r, g, b, a};
    }

    constexpr uint32_t packed() const
    {
        return (uint32_t(a) << 24) | (uint32_t(r) << 16) | (uint32_t(g) << 8) | uint32_t(b);
    }
};

} // namespace blit