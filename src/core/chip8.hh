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
        void LoadRom(std::string filePath);
        void Tick();
        void TimerTick();
        bool IsPlaySound() const;
        bool *GetScreenPixels();

        bool keyboard[16] = { false };

        bool IsWaitForKey() const;
        void UnwaitForKey(uint8_t keycode);

    private:
        uint16_t PC;
        Memory memory;
        Display display;
        Register reg;
        Stack stack;
        Timer timer;

        bool waitForKey = false;
        uint8_t waitingRegister = 0x00;

        uint16_t Fetch();
        void Initialize();
};
