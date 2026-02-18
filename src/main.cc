#include "core/chip8.hh"

#include <iostream>

int main()
{
    Chip8 chip8;
    chip8.LoadRom("roms/ibm_logo.ch8");
    chip8.Loop();

    return 0;
}