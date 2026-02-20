#include "timer.hh"

Timer::Timer()
{
    delay = 0;
    sound = 0;
}

void Timer::DecrementDelayValue()
{
    if (delay > 0)
    {
        --delay;
    }
}

void Timer::DecrementSoundValue()
{
    if (sound > 0)
    {
        --sound;
    }
}
