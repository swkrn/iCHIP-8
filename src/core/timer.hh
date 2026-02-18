#pragma once

#include <stdint.h>

class Timer
{
    void DecrementDelayValue();
    void DecrementSoundValue();

    bool ShouldPlaySound();

    private:
        uint8_t delay;
        uint8_t sound;
};