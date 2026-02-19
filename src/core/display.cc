#include "display.hh"

#include <cstring>

#include "const.hh"

bool Display::GetPixel(uint8_t x, uint8_t y)
{
    return screen[y + (x * SCREEN_WIDTH)];
}

void Display::SetPixel(uint8_t x, uint8_t y, bool value)
{
    screen[y + (x * SCREEN_WIDTH)] = value;
}

void Display::Clear()
{
    memset(screen, 0, SCREEN_WIDTH * SCREEN_HEIGHT);
}
