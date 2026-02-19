#include "memory.hh"
#include "const.hh"

#include <string>
#include <fstream>
#include <iostream>

void Memory::Initialize()
{
    memset(ram, 0, sizeof(ram));
    memcpy(&ram[0x50], FONTS, sizeof(FONTS));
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

 uint8_t Memory::GetAt(uint16_t address)
 {
    return ram[address];
 }
