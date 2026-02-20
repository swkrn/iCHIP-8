#pragma once

#include <stdint.h>

class Timer
{
    public:
        Timer();

        void DecrementDelayValue();
        void DecrementSoundValue();
        bool ShouldPlaySound();

        uint8_t delay;
        uint8_t sound;
};
