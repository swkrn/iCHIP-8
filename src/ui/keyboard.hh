#pragma once

#include "core/chip8.hh"

class Keybaord
{
    public:
        Keybaord(Chip8 &chip8);

        void Poll();

    private:
        Chip8 &chip8;
};
