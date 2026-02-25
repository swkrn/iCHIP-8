#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <stdint.h>

#include "const.hh"

class Memory
{
    public:

#if defined (DEBUG)
        void Debug_UI();
        bool hexAddr = true;
        bool hexValue = true;
#endif

        void Initialize();
        void CopyRomToMemory(std::string filePath);
        void CopyRomBytesToMemory(std::uint8_t *rom, size_t size);
        uint8_t GetAt(uint16_t address) const;
        void SetAt(uint16_t address, uint8_t value);

    private:
        uint8_t ram[MEMORY_SIZE];
};
