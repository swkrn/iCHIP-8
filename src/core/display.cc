#include "display.hh"

#include <cstring>

#include "const.hh"

bool Display::GetPixel(uint8_t x, uint8_t y)
{
    return screen[(y * SCREEN_WIDTH) + x];
}

void Display::SetPixel(uint8_t x, uint8_t y, bool value)
{
    screen[(y * SCREEN_WIDTH) + x] = value;
}

void Display::Clear()
{
    memset(screen, 0, sizeof(screen));
}
