#pragma once

#include <cstdint>
#include <algorithm>

struct Color
{
    uint8_t r, g, b, a;

    Color operator*(float x) const
    {
        return Color(std::clamp(r * x, 0.0f, 255.0f), 
                     std::clamp(g * x, 0.0f, 255.0f), 
                     std::clamp(b * x, 0.0f, 255.0f), 
                     a);
    }

    Color operator*(const Color& o) const
    {
        return Color((float)r * o.r / 255.0f, 
                     (float)g * o.g / 255.0f, 
                     (float)b * o.b / 255.0f, 
                     (float)a * o.a / 255.0f);
    }

    Color operator+(const Color& o) const
    {
        return Color(std::clamp(r + o.r, 0, 255), 
                     std::clamp(g + o.g, 0, 255), 
                     std::clamp(b + o.b, 0, 255), 
                     std::clamp(a + o.a, 0, 255));
    }
};

struct Colors
{
    static constexpr Color White = Color{255, 255, 255, 255};
    static constexpr Color Gray  = Color{127, 127, 127, 255};
    static constexpr Color Black = Color{0,   0,   0,   255};
    static constexpr Color Red   = Color{255, 0,   0,   255};
    static constexpr Color Green = Color{0,   255, 0,   255};
    static constexpr Color Blue  = Color{0,   0,   255, 255};

    static constexpr Color Yellow  = Color{255, 255, 0,   255};
    static constexpr Color Purple  = Color{128, 0,   128, 255};
    static constexpr Color Cyan    = Color{0,   255, 255, 255};
    static constexpr Color Orange  = Color{255, 165, 0,   255};
    static constexpr Color Magenta = Color{255, 0,   255, 255};

    static constexpr Color Sky          = Color{135, 206, 235, 255};
    static constexpr Color SkyEvening   = Color{16,  44,  84,  255};
    static constexpr Color SkyTropical  = Color{64, 196, 255, 255};

    static constexpr Color Grass = Color{76, 175, 80, 255};

    // static constexpr Color Sun = Color{255, 204, 0, 255};
    static constexpr Color Sun = Color{255, 223, 0, 255};
};
