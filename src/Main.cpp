#include "Engine.h"
#include "Material.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keycode.h>
#include <memory>
#include <iostream>
#include <numbers>

// Орбита
// static const float r = 40.0f;
// static const float h = 10.0f;
// static float phi = 0.0f;
// static Vec3 from = {0, h, -r};
// static Vec3 to = {0, 0, 0};

// Персонаж
static Vec3 pos = {0, -1.5, 20};
// Перед право верх
static Vec3 F = {0, 0, 1}, R = {1, 0, 0};
static Vec3 PF = {0, 0, 1}, PR = {1, 0, 0};
float speed = 35.0f, rotSpeed = 150.0f;
float yaw = 3.1415f, pitch = 0.0f;

// Клавиши
bool left = false, right = false, forward = false, backward = false;
bool rotRight = false, rotLeft = false, rotUp = false, rotDown = false;

std::shared_ptr<Sphere> p;

void update(Engine& engine, float dt)
{
    std::cout << "fps = " << 1 / dt << "\n";

    // Вращение по орбите
    // if (left) phi += 0.1;
    // if (right) phi -= 0.1;
    // from = {std::sin(phi) * r, 5, std::cos(phi) * r};

    float angle = rotSpeed * dt * std::numbers::pi_v<float> / 180.0f;

    if (rotRight) yaw += angle;
    if (rotLeft)  yaw -= angle;

    if (rotUp)   pitch += angle;
    if (rotDown) pitch -= angle;

    pitch = std::clamp(
        pitch,
        -89.0f * std::numbers::pi_v<float> / 180.0f,
        89.0f * std::numbers::pi_v<float> / 180.0f
    );
    F.x = std::sin(yaw) * std::cos(pitch);
    F.y = std::sin(pitch);
    F.z = std::cos(yaw) * std::cos(pitch);

    F = F.norm();

    PF = {std::sin(yaw), 0.0f, std::cos(yaw)};
    PR = {std::cos(yaw), 0.0f, -std::sin(yaw)};

    if (forward) pos = pos + PF * speed * dt;
    if (backward) pos = pos - PF * speed * dt;
    if (right) pos = pos + PR * speed * dt;
    if (left) pos = pos - PR * speed * dt;

    p->pos = pos - F * 3.2f;

    engine.camLookAt(pos, pos + F);
}
void events(Engine& engine, const SDL_Event& event)
{
    if (event.type == SDL_EVENT_KEY_DOWN)
    {
        if (event.key.scancode == SDL_SCANCODE_W) forward = true;
        if (event.key.scancode == SDL_SCANCODE_S) backward = true;
        if (event.key.scancode == SDL_SCANCODE_A) left = true;
        if (event.key.scancode == SDL_SCANCODE_D) right = true;
        if (event.key.scancode == SDL_SCANCODE_LEFT) rotLeft = true;
        if (event.key.scancode == SDL_SCANCODE_RIGHT) rotRight = true;
        if (event.key.scancode == SDL_SCANCODE_UP) rotUp = true;
        if (event.key.scancode == SDL_SCANCODE_DOWN) rotDown = true;
    }
    else if (event.type == SDL_EVENT_KEY_UP)
    {
        if (event.key.scancode == SDL_SCANCODE_W) forward = false;
        if (event.key.scancode == SDL_SCANCODE_S) backward = false;
        if (event.key.scancode == SDL_SCANCODE_A) left = false;
        if (event.key.scancode == SDL_SCANCODE_D) right = false;
        if (event.key.scancode == SDL_SCANCODE_LEFT) rotLeft = false;
        if (event.key.scancode == SDL_SCANCODE_RIGHT) rotRight = false;
        if (event.key.scancode == SDL_SCANCODE_UP) rotUp = false;
        if (event.key.scancode == SDL_SCANCODE_DOWN) rotDown = false;
    }
    // else if (event.type == SDL_EVENT_MOUSE_MOTION)
    // {
    //     event.motion.x
    // }
}

void addMiky(Engine& engine, Vec3 pos)
{
    auto s1 = std::make_shared<Sphere>(pos, 6);
    auto s2 = std::make_shared<Sphere>(pos + Vec3{3,3,0}, 3);
    auto s3 = std::make_shared<Sphere>(pos + Vec3{-3,3,0}, 3);

    // s1->mat = Materials::Glass;
    // s2->mat = Materials::Glass;
    // s3->mat = Materials::Glass;
    s1->mat.kd = Colors::Red;
    s2->mat.kd = Colors::Red;
    s3->mat.kd = Colors::Red;
    
    engine.addEntity(s1);
    engine.addEntity(s2);
    engine.addEntity(s3);
}

void addRoom(Engine& engine)
{
    auto floor1 = std::make_shared<Triangle>(Vec3{ 20, -10,  20}, Vec3{ 20, -10, -20}, Vec3{-20, -10, -20});
    auto floor2 = std::make_shared<Triangle>(Vec3{-20, -10, -20}, Vec3{-20, -10,  20}, Vec3{ 20, -10,  20});
    auto top1   = std::make_shared<Triangle>(Vec3{ 20,  10,  20}, Vec3{-20,  10, -20}, Vec3{ 20,  10, -20});
    auto top2   = std::make_shared<Triangle>(Vec3{-20,  10, -20}, Vec3{ 20,  10,  20}, Vec3{-20,  10,  20});
    auto front1 = std::make_shared<Triangle>(Vec3{ 20, -10,  20}, Vec3{-20,  10,  20}, Vec3{ 20,  10,  20});
    auto front2 = std::make_shared<Triangle>(Vec3{-20, -10,  20}, Vec3{-20,  10,  20}, Vec3{ 20, -10,  20});
    auto back1  = std::make_shared<Triangle>(Vec3{ 20, -10, -20}, Vec3{ 20,  10, -20}, Vec3{-20,  10, -20});
    auto back2  = std::make_shared<Triangle>(Vec3{-20, -10, -20}, Vec3{ 20, -10, -20}, Vec3{-20,  10, -20});
    auto right1 = std::make_shared<Triangle>(Vec3{ 20, -10,  20}, Vec3{ 20,  10,  20}, Vec3{ 20,  10, -20});
    auto right2 = std::make_shared<Triangle>(Vec3{ 20, -10, -20}, Vec3{ 20, -10,  20}, Vec3{ 20,  10, -20});
    auto left1  = std::make_shared<Triangle>(Vec3{-20, -10,  20}, Vec3{-20,  10, -20}, Vec3{-20,  10,  20});
    auto left2  = std::make_shared<Triangle>(Vec3{-20, -10, -20}, Vec3{-20,  10, -20}, Vec3{-20, -10,  20});

    floor1->mat.kd = Colors::Blue;
    floor2->mat.kd = Colors::Blue;
    top1->mat.kd = Colors::Red;
    top2->mat.kd = Colors::Red;
    front1->mat.kd = Colors::Green;
    front2->mat.kd = Colors::Green;
    back1->mat.kd = Colors::Yellow;
    back2->mat.kd = Colors::Yellow;
    right1->mat = Materials::Mirror;
    right2->mat = Materials::Mirror;
    left1->mat.kd = Colors::Cyan;
    left2->mat.kd = Colors::Cyan;

    engine.addEntity(floor1);
    engine.addEntity(floor2);
    engine.addEntity(top1);
    engine.addEntity(top2);
    engine.addEntity(front1);
    engine.addEntity(front2);
    engine.addEntity(back1);
    engine.addEntity(back2);
    engine.addEntity(right1);
    engine.addEntity(right2);
    engine.addEntity(left1);
    engine.addEntity(left2);
}

void addLights(Engine& engine)
{
    auto l1 = std::make_shared<PointLight>(Vec3{3000,10000,3000}, Colors::White, 100'000'000);
    auto l2 = std::make_shared<PointLight>(Vec3{-10,10,10}, Colors::Blue, 300);

    engine.addLight(l1);
    engine.addLight(l2);
}

void addPlayer(Engine& engine)
{
    p = std::make_shared<Sphere>(Vec3{0,0,0}, 3);

    engine.addEntity(p);
}

void addGrass(Engine& engine)
{
    auto grass1 = std::make_shared<Triangle>(Vec3{ 1000, -10,  1000}, Vec3{ 1000, -10, -1000}, Vec3{-1000, -10, -1000});
    auto grass2 = std::make_shared<Triangle>(Vec3{-1000, -10, -1000}, Vec3{-1000, -10,  1000}, Vec3{ 1000, -10,  1000});
    grass1->mat = Materials::Grass;
    grass2->mat = Materials::Grass;

    engine.addEntity(grass1);
    engine.addEntity(grass2);
}

int main()
{
    Engine engine(update, events);

    addLights(engine);
    addPlayer(engine);
    // addGrass(engine);
    addMiky(engine, Vec3{0, -5, 0});
    addRoom(engine);

    // auto bunny = std::make_shared<Model>(Vec3{2, -13.5, 0}, 100, "./models/bun_zipper_res4/bun_zipper_res4.obj");
    // bunny->mat = Materials::Glass;
    // engine.addEntity(bunny);
    // auto rat = std::make_shared<Model>(Vec3{0, 0, 0}, 5, "models/rat_bl/Rat-bl.obj");
    // engine.addEntity(rat);
    // auto hh = std::make_shared<Model>(Vec3{0, 0, 0}, 3, "models/hedgehog-bl/Hadgehog-bl.obj");
    // engine.addEntity(hh);

    engine.run();

    return 0;
}