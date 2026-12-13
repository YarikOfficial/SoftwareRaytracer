#include "Engine.h"
#include "Camera.h"
#include "Entity.h"
#include "Geometry.h"
#include "Light.h"
#include "Material.h"

#include <SDL3/SDL.h>

#include <SDL3/SDL_events.h>
#include <cmath>
#include <iostream>
#include <thread>
#include <chrono>

#ifdef TRACY_ENABLE
#include <tracy/Tracy.hpp>
#else
#define ZoneScopedN(name)
#define FrameMark
#endif

Engine::Engine()
{
    std::cout << "Engine initialized\n";
}

Engine::Engine(std::function<void(Engine&, float)> update,
               std::function<void(Engine&, const SDL_Event&)> events) 
               : update(update), events(events)
{
    Engine();
}

void Engine::drawer(int start, int end) 
{
    ZoneScopedN("Render pixel range");
    std::vector<Ray> rays = scene.camera.generateRays(start, end);
    for (std::size_t i = 0; i < rays.size(); ++i) 
        scene.camera.setPixel(rays[i].x, rays[i].y, trace(rays[i]));
}

void Engine::draw()
{
    ZoneScopedN("Render frame");
    FrameMark;
    std::size_t nRays = scene.camera.getWidth() * scene.camera.getHeight();
    std::size_t wChunk = nRays / tCount;
    for (int i = 0; i < tCount; ++i)
    {
        int start = i * wChunk;
        int end = start + wChunk - 1;
        threads[i] = std::thread(&Engine::drawer, this, start, end);
    }
    for (auto& t : threads) t.join();
} 

void Engine::run() 
{
    running = true;
    scene.camera.initSDL();

    std::cout << "Engine started\n";
    auto prev = Clock::now();
    while (running)
    {
        auto now = Clock::now();
        float dt = std::chrono::duration<float>(now - prev).count();
        prev = now;

        update(*this, dt);
        draw();
        scene.camera.drawSDL();

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT ||
                event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
                stop();
            else events(*this, event);
        }
    }

    scene.camera.freeSDL();

    std::cout << "Engine stopped\n";
}

void Engine::stop()
{
    running = false;
}

Color Engine::diffuse(const Vec3& point, const Vec3& norm, const Material& mat, const PointLight& light)
{
    // Shadow ray
    Vec3 s = light.pos - point;
    // Дистанция
    float dist = s.mod();
    if (dist <= 0) return Colors::Black;
    // Проекция нормали на shadow ray
    float proj = (norm * (s / dist));
    if (proj <= 0) return Colors::Black;
    // Сила света
    float attentuation = light.intensity / (dist * dist + 1.0f);
    // Смешиваем цвет света и материала
    Color diffuse = mat.kd * light.col;

    return diffuse * proj * attentuation * (1.0f - mat.transparency);
}

Color Engine::specular(const Vec3& point, const Vec3& norm, const Material& mat, const PointLight& light, const Vec3& viewDir)
{
    // Shadow ray
    Vec3 s = light.pos - point;
    // Вектор от точки к свету
    Vec3 L = s.norm();
    // Дистанция
    float dist = s.mod();
    // Вектор от точки к камере
    Vec3 V = viewDir.norm(); 
    // Полувектор (биссектриса между светом и камерой)
    Vec3 H = (L + V).norm();
    // Считаем угол
    float NdotH = norm * H;
    // Если свет или камера сзади поверхности — блика нет
    if (NdotH <= 0.0f) return Colors::Black;
    // Возводим в степень shininess
    float specFactor = std::pow(NdotH, mat.shininess);
    // Сила света
    float attentuation = light.intensity / (dist * dist + 1.0f);
    // Смешиваем цвет света и блика материала
    Color specular = mat.ks * light.col;
    
    return specular * specFactor * attentuation;
}

Color Engine::trace(Ray& r)
{
    ZoneScopedN("Trace ray");
    r.bounce++;

    // Лимит отражений
    if (r.bounce > scene.camera.bounceMax) return Colors::Black;

    // Находим ближайший энтити
    HitRecord hit{};
    bool hadHit = false;
    for (const auto& e : scene.entities) {
        HitRecord newHit;
        // Есть пробитие
        if (!e->rayCollides(r, newHit)) continue;
        // Это ближайшее?
        if (hadHit && newHit.t > hit.t) continue;

        hit = newHit;
        hadHit = true;
    }
    if (!hadHit) return Colors::Sky;

    // Преломление
    Vec3 N = hit.norm;
    Vec3 I = r.D;
    float Kr = hit.mat.reflectivity, Kt = 0.0f;
    Color tCol = Colors::Black;
    if (hit.mat.transparency > 0)
    {
        // Snell's law (n_1*sinPhi_i = n_2*sinPhi_t)
        float n1 = 1.0f, n2 = hit.mat.ior;

        float cosI = -(N * I);
        if (cosI < 0.0f)
        {
            N = N * -1.0f;
            cosI = -cosI;
            std::swap(n1, n2);
        }
        float n = n1 / n2;
        float sinT2 = n * n * (1.0f - cosI * cosI);
        if (sinT2 <= 1.0f)
        {
            float cosT = std::sqrt(1.0 - sinT2);
            Vec3 T = I * n + N * (n * cosI - cosT);

            // Шлик R(θ) = R₀ + (1 − R₀)(1 − cosθ)⁵
            float r0 = (n1 - n2) / (n1 + n2);
            r0 *= r0;
            float cosTheta = (n1 <= n2) ? cosI : cosT;
            Kr = r0 + (1.0f - r0) * std::pow(1.0f - cosTheta, 5.0f);
            Kr = std::clamp(Kr, 0.0f, 1.0f);
            Kt = 1.0f - Kr;

            Vec3 origin = hit.P + T * 0.001f;
            Ray tRay = {origin, origin + T, 0, 0, r.bounce};
            tCol = trace(tRay);
        }
        else {
            Kr = 1.0f; 
            Kt = 0.0f;
        }
    }
    
    // Отражение
    Color rCol = Colors::Black;
    if (Kr > 0)
    {
        Vec3 R = r.D - N * 2 * (r.D * N);
        Vec3 origin = hit.P + N * 0.001f;
        Ray rRay = {origin, origin + R, 0, 0, r.bounce};
        rCol = trace(rRay);
    }

    // Смешиваем отражение и преломление
    Color color = rCol * Kr + tCol * Kt;

    // Точечные источники света (Shadow ray)
    for (const auto& l : scene.pointLights) {
        color = color + diffuse(hit.P, N, hit.mat, *l)
                      + specular(hit.P, N, hit.mat, *l, -r.D);
    }

    Color ambience = hit.mat.kd * hit.mat.ka;
    return color + ambience;
}

void Engine::addEntity(std::shared_ptr<Entity> e)
{
    scene.entities.push_back(e);
}

void Engine::addLight(std::shared_ptr<PointLight> l)
{
    scene.pointLights.push_back(l);
}

void Engine::camLookAt(Vec3 from, Vec3 to)
{
    scene.camera.lookAt(from, to);
}
