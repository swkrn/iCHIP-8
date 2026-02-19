#pragma once

#include <stdint.h>

class Register
{
    public:
        Register();

        uint16_t I;
        uint8_t V[16];
};
