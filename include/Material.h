#pragma once

#include "Color.h"

struct Material
{
    float ka;            // Фоновый цвет
    Color kd;            // Диффузный цвет
    Color ks;            // Цвет блика

    float shininess;     // Размер блика
    float reflectivity;  // Коэффициент отражения (0.0 - 1.0)
    float transparency;  // Прозрачность (0.0 - 1.0)
    float ior;           // Показатель преломления (1.0, 1.5 и т.д.)

    float Emission = 0;  // СВЕЧЕНИЕ
};

struct Materials
{
    static constexpr Material Standard{
        0.15f, Colors::Gray, Colors::White,
        5.0f, 0.08f, 0.0f, 0.0f,
        0.0f
    };

    static constexpr Material Grass{
        0.15f, Colors::Grass, Colors::Gray,
        0.8f, 0.0f, 0.0f, 0.0f,
        0.0f
    };

    static constexpr Material Glass{
        0.15f, Colors::Blue, Colors::White,
        30.0f, 0.0f, 0.95f, 1.5f,
        0.0f
    };

    static constexpr Material Mirror{
        0.15f, Colors::Black, Colors::White,
        100.0f, 0.95f, 0.0f, 0.0f,
        0.0f
    };
};