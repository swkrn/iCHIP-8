#include "memory.hh"
#include "const.hh"

#include <cstdint>
#include <cstring>
#include <string>
#include <fstream>
#include <iostream>

void Memory::Initialize()
{
    memset(ram, 0, sizeof(ram));
    memcpy(&ram[FONT_ADDRESS], FONTS, sizeof(FONTS));
}

void Memory::CopyRomToMemory(std::string filePath)
{
    std::cout << "Load rom: " << filePath << std::endl;
    std::ifstream file(filePath, std::ios::in | std::ios::binary);

    if (!file)
    {
        std::cerr << "Error opening rom file!" << std::endl;
        exit(1);
    }

    file.seekg(0, std::ios::end);
    std::streampos fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    file.read((char *)&ram[0x200], fileSize);
}

void Memory:: CopyRomBytesToMemory(std::uint8_t *rom, size_t size)
{
    memcpy(&ram[0x200], rom, size);
}

uint8_t Memory::GetAt(uint16_t address) const
{
return ram[address];
}

void Memory::SetAt(uint16_t address, uint8_t value)
{
    ram[address] = value;
}
