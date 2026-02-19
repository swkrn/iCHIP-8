#include "chip8.hh"

#include <stdint.h>
#include <cstdio>

Chip8::Chip8()
{
    memory.Initialize();
    display.Clear();
    PC = PROGRAM_START_ADDRESS;
}

void Chip8::LoadRom(std::string filePath)
{
    memory.CopyRomToMemory(filePath);
}

void Chip8::Tick()
{
    uint16_t instruction = Fetch();

#ifdef DEBUG
    printf("Tick - instruction: 0x%04x\n", instruction);
#endif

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
    uint8_t X = instruction >> 8 & 0x0F;
    uint8_t Y = instruction >> 4 & 0x0F;
    uint8_t N = instruction & 0x0F;
    uint8_t NN = instruction & 0xFF;
    uint16_t NNN = instruction & 0x0FFF;

    switch (instruction)
    {
    case 0x00E0:
        display.Clear();
        return;
    }

    uint8_t cmd = instruction >> 12;
    switch (cmd)
    {
    case 0x1:
        PC = NNN;
        break;

    case 0x6:
        reg.V[X] = NN;
        break;

    case 0x7:
        reg.V[X] += NN;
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

            for (int k = 0; k < 8; ++k) {
                uint8_t px = (locX + k) & (SCREEN_WIDTH - 1);
                uint8_t py = (locY + i) & (SCREEN_HEIGHT - 1);

                bool currentPixel = display.GetPixel(px, py);
                bool toXorPixel = (sprite >> (7 - k)) & 1;

                bool pixel  = currentPixel ^ toXorPixel;

                if (currentPixel && !pixel)
                {
                    reg.V[0xF] = 1;
                }
                display.SetPixel(px, py, pixel);
            }
        }
        break;
    }
}
