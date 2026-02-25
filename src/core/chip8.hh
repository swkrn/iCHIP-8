#pragma once

#include <cstddef>
#include <stdint.h>
#include <string>
#include <thread>
#include <atomic>


#include "stack.hh"
#include "timer.hh"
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
        void LoadRomBytes(uint8_t *rom, size_t size);

        void Start();
        void Stop();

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

        std::thread tickWorker;
        std::thread timerTickWorker;
        std::atomic<bool> running{false};

        uint16_t Fetch();
        void Initialize();
};
