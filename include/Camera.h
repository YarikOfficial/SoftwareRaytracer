#pragma once

#include "Geometry.h"
#include "Color.h"

#include <SDL3/SDL.h>

#include <vector>

class Camera
{
public:
    static constexpr std::size_t defaultWidth = 800, defaultHeight = 600;
    static constexpr float defaultFOV = 90;
private:
    // Фреймбуфер
    std::vector<Color> fb;
    std::size_t width, height;

    // SDL
    SDL_Window* windowSDL = nullptr;
    SDL_Texture* textureSDL = nullptr;
    SDL_Renderer* rendererSDL = nullptr;

    // Камера
    Vec3 F, R, U;
    float scale;

    // Лучи
    std::size_t nRays = defaultWidth * defaultHeight;

public:
    // Камера
    Vec3 pos;
    float fov;
    float aspect;
    float focal = 1.0f;
    std::size_t bounceMax = 5;

    Camera(Vec3 pos = Vec3{0, 0, 0}, float fov = defaultFOV, 
           std::size_t width = defaultWidth, std::size_t height = defaultHeight) 
        : pos(pos), fov(fov), aspect(static_cast<float>(width) / height), 
        width(width), height(height), fb(width * height),
        scale(2.0f * std::tan(fov * std::numbers::pi / 360.0f)) { }

    // Камера
    void lookAt(Vec3 to) { lookAt(pos, to); }
    void lookAt(Vec3 from, Vec3 to);
    // Переводит координаты буфера в координаты сцены
    Vec3 pixelInScene(std::size_t x, std::size_t y);

    // SDL
    void initSDL();
    void drawSDL();
    void freeSDL();

    // Лучи
    std::vector<Ray> generateRays(std::size_t start, std::size_t end);
    void setRays(std::size_t n) { nRays = n; }

    // Фреймбуфер
    void setPixel(std::size_t x, std::size_t y, Color col) { fb[x + y * width] = col; }
    Color getPixel(std::size_t x, std::size_t y) { return fb[x + y * width]; }
    void clearFramebuffer() { std::fill(fb.begin(), fb.end(), Colors::Black); }

    int getWidth();
    int getHeight();
    Vec3 getR();
};