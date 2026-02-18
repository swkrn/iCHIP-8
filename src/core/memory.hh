#pragma once

#include <fstream>
#include <iostream>
#include <stdint.h>

class Memory
{
    public:
        void Initialize();
        void CopyRomToMemory(std::string filePath);
        uint8_t GetAt(uint16_t address);

    private:
        uint8_t ram[4096];
};