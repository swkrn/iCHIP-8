#include "keyboard.hh"
#include "core/chip8.hh"
#include <SDL_events.h>

const uint8_t keymaps[] =
{
    [SDL_SCANCODE_1] = 0x1,
    [SDL_SCANCODE_2] = 0x2,
    [SDL_SCANCODE_3] = 0x3,
    [SDL_SCANCODE_4] = 0xC,

    [SDL_SCANCODE_Q] = 0x4,
    [SDL_SCANCODE_W] = 0x5,
    [SDL_SCANCODE_E] = 0x6,
    [SDL_SCANCODE_R] = 0xD,

    [SDL_SCANCODE_A] = 0x7,
    [SDL_SCANCODE_S] = 0x8,
    [SDL_SCANCODE_D] = 0x9,
    [SDL_SCANCODE_F] = 0xE,

    [SDL_SCANCODE_Z] = 0xA,
    [SDL_SCANCODE_X] = 0x0,
    [SDL_SCANCODE_C] = 0xB,
    [SDL_SCANCODE_V] = 0xF,
};

Keybaord::Keybaord(Chip8 &chip8)
    : chip8{chip8} {}

void Keybaord::Poll()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_KEYDOWN:
                if (chip8.IsWaitForKey())
                {
                    SDL_Scancode scancode = event.key.keysym.scancode;
                    chip8.UnwaitForKey(keymaps[scancode]);
                }
            case SDL_KEYUP:
            {
                SDL_Scancode scancode = event.key.keysym.scancode;
                bool pressed = (event.type == SDL_KEYDOWN);

                chip8.keyboard[keymaps[scancode]] = pressed;
            }
        }
    }
}
