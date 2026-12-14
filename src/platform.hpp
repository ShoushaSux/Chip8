#pragma once

#include <cstdint>
#include <SDL.h>

class Platform
{
public:
    Platform(char const* title, int windowWidth, int windowHeight,
             int textureWidth, int textureHeight);
    ~Platform();

    Platform(const Platform&) = delete;
    Platform& operator=(const Platform&) = delete;

    void Update(void const* buffer, int pitch);
    bool ProcessInput(uint8_t* keys);   // returns true when the user wants to quit

private:
    SDL_Window*   window{};
    SDL_Renderer* renderer{};
    SDL_Texture*  texture{};
};
