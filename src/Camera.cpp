#include "Camera.h"

#include <SDL3/SDL_video.h>

#ifdef TRACY_ENABLE
#include <tracy/Tracy.hpp>
#else
#define ZoneScopedN(name)
#endif

std::vector<Ray> Camera::generateRays(std::size_t start, std::size_t end)
{
    ZoneScopedN("Generate rays");
    std::size_t pixCount = width * height;

    std::vector<Ray> rays;
    rays.reserve(end - start + 1);

    for (std::size_t i = start; i <= end && i < pixCount; ++i)
    {
        std::size_t x = i % width;
        std::size_t y = i / width;

        rays.push_back(Ray{pos, pixelInScene(x, y), x, y});
    }

    return rays;
}

void Camera::lookAt(Vec3 from, Vec3 to)
{
    pos = from;
    F = (from - to).norm();
    R = F.cross(Vec3{0, 1, 0}).norm();
    U = R.cross(F).norm();
}

Vec3 Camera::pixelInScene(std::size_t x, std::size_t y)
{
    float dx = ((static_cast<float>(x) + 0.5f) / width - 0.5f) * scale * focal * aspect;
    float dy = -((static_cast<float>(y) + 0.5f) / height - 0.5f) * scale * focal;

    // Праворукая система координат (x - вправо, y - вверх, z - на камеру)
    // Vec3 C = {dx, dy, -1.0f};

    Vec3 dir = R * dx + U * dy + F * -1.0f;

    return pos + dir;
}

void Camera::initSDL()
{
    SDL_Init(SDL_INIT_VIDEO);

    windowSDL = SDL_CreateWindow(
        "Ray Tracer",
        width, height,
        0
    );

    SDL_SetWindowMinimumSize(windowSDL, width, height);
    SDL_SetWindowMaximumSize(windowSDL, width, height);
    SDL_SetWindowSize(windowSDL, width, height);

    rendererSDL = SDL_CreateRenderer(windowSDL, nullptr);

    textureSDL = SDL_CreateTexture(
        rendererSDL,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );
}

void Camera::freeSDL()
{
    SDL_DestroyTexture(textureSDL);
    SDL_DestroyRenderer(rendererSDL);
    SDL_DestroyWindow(windowSDL);
    SDL_Quit();
}

void Camera::drawSDL()
{
    SDL_UpdateTexture(
        textureSDL,
        nullptr,
        fb.data(),
        width * sizeof(fb[0])
    );

    SDL_RenderClear(rendererSDL);
    SDL_RenderTexture(rendererSDL, textureSDL, nullptr, nullptr);
    SDL_RenderPresent(rendererSDL);
}

int Camera::getWidth()
{
    return width;
}
int Camera::getHeight()
{
    return height;
}
Vec3 Camera::getR()
{
    return R;
}
