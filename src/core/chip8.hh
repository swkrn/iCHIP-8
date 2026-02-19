#pragma once

#include <stdint.h>
#include <string>

#include "memory.hh"
#include "display.hh"
#include "register.hh"

class Chip8
{
    public:
#if defined (DEBUG)
        void DebugUI();
#endif
        Chip8();

        void LoadRom(std::string filePath);
        void Tick();
        bool *GetSceenPixels();

    private:
        uint16_t PC;
        Memory memory;
        Display display;
        Register reg;

        uint16_t Fetch();
        void Execute(uint16_t instruction);
};
