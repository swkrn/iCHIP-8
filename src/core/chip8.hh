#pragma once

#include <stdint.h>
#include <string>

#include "core/stack.hh"
#include "core/timer.hh"
#include "memory.hh"
#include "display.hh"
#include "register.hh"

class Chip8
{
    public:

#if defined (DEBUG)
        void Debug_UI();
#endif

        Chip8();

        void LoadRom(std::string filePath);
        void Tick();
        void TimerTick();
        bool IsPlaySound();
        bool *GetSceenPixels();

        bool keyboard[16] = { false };

    private:
        uint16_t PC;
        Memory memory;
        Display display;
        Register reg;
        Stack stack;
        Timer timer;

        uint16_t Fetch();
};
