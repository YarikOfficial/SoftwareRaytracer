#pragma once

#include "Geometry.h"
#include "Color.h"

struct PointLight
{
    Vec3 pos;
    Color col;
    float intensity;
};