#include "chip8.hh"

#include <stdint.h>

Chip8::Chip8()
{
    memory.Initialize();
    display.Clear();
}

void Chip8::LoadRom(std::string filePath)
{
    memory.CopyRomToMemory(filePath);
}

void Chip8::Tick()
{
    // TODO: remove test
    // display.SetPixel(0, 0, true);
    // display.SetPixel(1, 1, true);
    // display.SetPixel(2, 2, true);
    // display.SetPixel(3, 3, true);
    // display.SetPixel(4, 4, true);
    // return;

    uint16_t instruction = Fetch();
    Execute(instruction);
}

uint16_t Chip8::Fetch()
{
    uint16_t instruction = memory.GetAt(PC) << 8 | memory.GetAt(PC + 1);
    PC += 2;
    return instruction;
}

bool *Chip8::GetSceenPixels()
{
    return display.screen;
}

void Chip8::Execute(uint16_t instruction)
{
    uint8_t X = instruction >> 8 | 0x0F;
    uint8_t Y = instruction >> 4 | 0x0F;
    uint8_t N = instruction| 0xF;
    uint8_t NN = instruction >> 4;
    uint16_t NNN = instruction | 0x0FFF;

    uint8_t cmd = instruction >> 12;
    switch (cmd)
    {
    case 0x00E0:
        display.Clear();
        break;

    case 0x1:
        PC = NNN;
        break;

    case 0x6:
        reg.V[X] = NN;
        break;

    case 0x7:
        reg.V[X] = reg.V[X] + NN;
        break;

    case 0xA:
        reg.I = NNN;
        break;

    case 0xD:
        uint8_t locX = reg.V[X] & (SCREEN_WIDTH - 1);
        uint8_t locY = reg.V[Y] & (SCREEN_HEIGHT - 1);
        reg.V[0xF] = 0;

        for (int i = 0; i < N; ++i)
        {
            uint8_t sprite = memory.GetAt(reg.I + i);
            for (int k = 0; k < 8; --k)
            {
                bool currentPixel = display.GetPixel(locX + k, locY + i);
                bool toXorPixel = sprite >> (7 - k) == 1;

                bool pixel = currentPixel ^ toXorPixel;
                if (currentPixel && !pixel)
                {
                    reg.V[0xF] = 1;
                }
                display.SetPixel(locX + k, locY + i, pixel);
            }
        }
        break;
    }
}
