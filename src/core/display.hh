#pragma once

#include <stdint.h>

#include "const.hh"

class Display
{
    public:
        bool GetPixel(uint8_t x, uint8_t y);
        void SetPixel(uint8_t x, uint8_t y, bool value);
        void Clear();
    private:
        bool screen[SCREEN_WIDTH * SCREEN_HEIGHT];
};