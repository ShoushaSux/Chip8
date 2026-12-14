#include "platform.hpp"

#include <cstdlib>
#include <iostream>

namespace
{
// CHIP-8 keypad -> QWERTY:
//   1 2 3 C      1 2 3 4
//   4 5 6 D  =>  Q W E R
//   7 8 9 E      A S D F
//   A 0 B F      Z X C V
struct KeyMap { SDL_Keycode sym; int chip8Key; };

const KeyMap KEYMAP[] =
{
    {SDLK_x, 0x0}, {SDLK_1, 0x1}, {SDLK_2, 0x2}, {SDLK_3, 0x3},
    {SDLK_q, 0x4}, {SDLK_w, 0x5}, {SDLK_e, 0x6}, {SDLK_a, 0x7},
    {SDLK_s, 0x8}, {SDLK_d, 0x9}, {SDLK_z, 0xA}, {SDLK_c, 0xB},
    {SDLK_4, 0xC}, {SDLK_r, 0xD}, {SDLK_f, 0xE}, {SDLK_v, 0xF},
};
} // namespace

Platform::Platform(char const* title, int windowWidth, int windowHeight,
                   int textureWidth, int textureHeight)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        std::exit(EXIT_FAILURE);
    }

    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              windowWidth, windowHeight, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                SDL_TEXTUREACCESS_STREAMING, textureWidth, textureHeight);

    if (!window || !renderer || !texture)
    {
        std::cerr << "SDL setup failed: " << SDL_GetError() << "\n";
        std::exit(EXIT_FAILURE);
    }
}

Platform::~Platform()
{
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Platform::Update(void const* buffer, int pitch)
{
    SDL_UpdateTexture(texture, nullptr, buffer, pitch);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}

bool Platform::ProcessInput(uint8_t* keys)
{
    bool quit = false;
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
        case SDL_QUIT:
            quit = true;
            break;

        case SDL_KEYDOWN:
        case SDL_KEYUP:
        {
            if (event.key.keysym.sym == SDLK_ESCAPE) { quit = true; break; }

            uint8_t pressed = (event.type == SDL_KEYDOWN) ? 1 : 0;
            for (const auto& k : KEYMAP)
            {
                if (k.sym == event.key.keysym.sym) keys[k.chip8Key] = pressed;
            }
        } break;
        }
    }
    return quit;
}
