#pragma once

#include <string>
#include <stdint.h>

class Memory
{
    public:
        void Initialize();
        void CopyRomToMemory(std::string filePath);
        uint8_t GetAt(uint16_t address) const;
        void SetAt(uint16_t address, uint8_t value);

    private:
        uint8_t ram[4096];
};
