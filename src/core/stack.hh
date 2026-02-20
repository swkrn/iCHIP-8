#pragma once

#include <cstdint>
#include <stdint.h>

class Stack
{
    public:
        Stack();

        void Push(uint16_t value);
        uint16_t Pop();

    private:
        uint16_t stack[16];
        int8_t sp;
};
