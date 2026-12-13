#pragma once

#include <vector>
#include <memory>

#include "Light.h"
#include "Camera.h"
#include "Entity.h"

struct Scene
{
    Camera camera;
    std::vector<std::shared_ptr<PointLight>> pointLights;
    std::vector<std::shared_ptr<Entity>> entities;
};