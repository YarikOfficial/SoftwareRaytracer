#pragma once

#include "Light.h"
#include "Scene.h"
#include <functional>
#include <thread>

class Engine
{
private:
    Scene scene;
    bool running = false;

    constexpr static std::size_t tCount = 16;
    constexpr static std::size_t rayChunk = Camera::defaultWidth * Camera::defaultHeight * 0.05;

    std::thread threads[tCount];
    using Clock = std::chrono::steady_clock;
    
    void drawer(int start, int end);
    void draw();
    Color trace(Ray& r);
    Color diffuse(const Vec3& point, const Vec3& norm, const Material& mat, const PointLight& light);
    Color specular(const Vec3& point, const Vec3& norm, const Material& mat, const PointLight& light, const Vec3& viewDir);

    std::function<void(Engine&, float dt)> update = nullptr;
    std::function<void(Engine&, const SDL_Event&)> events = nullptr;
    
public:
    Engine();
    Engine(std::function<void(Engine&, float)> update,
           std::function<void(Engine&, const SDL_Event&)> events);
    void run();
    void stop();
    void addEntity(std::shared_ptr<Entity> e);
    void addLight(std::shared_ptr<PointLight> l);
    void camLookAt(Vec3 from, Vec3 to);
};