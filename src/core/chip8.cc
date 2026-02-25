#include "chip8.hh"
#include "const.hh"

#include <cstdint>
#include <cstdlib>
#include <stdint.h>
#include <thread>

void Chip8::Initialize()
{
    memory.Initialize();
    display.Clear();
    PC = PROGRAM_START_ADDRESS;

    srand(time(0));
}

void Chip8::LoadRom(std::string filePath)
{
    Initialize();
    memory.CopyRomToMemory(filePath);
}

void Chip8::LoadRomBytes(uint8_t *rom, size_t size)
{
    Initialize();
    memory.CopyRomBytesToMemory(rom, size);
}

void Chip8::Start()
{
    if (running)
    {
        return;
    }
    running = true;

    tickWorker = std::thread([this]() {
        while (running)
        {
            this->Tick();
             std::this_thread::sleep_for(std::chrono::microseconds(1000000 / CPU_HZ));
        }
    });

    timerTickWorker = std::thread([this]() {
        while (running)
        {
            this->TimerTick();
            std::this_thread::sleep_for(std::chrono::microseconds(1000000 / TIMER_HZ));
        }
    });
}

void Chip8::Stop()
{
    running = false;

    if (tickWorker.joinable())
    {
        tickWorker.join();
    }

    if (timerTickWorker.joinable())
    {
        timerTickWorker.join();
    }
}

bool *Chip8::GetScreenPixels()
{
    return display.screen;
}

uint16_t Chip8::Fetch()
{
    return memory.GetAt(PC) << 8 | memory.GetAt(PC + 1);
}

void Chip8::Tick()
{
    if (waitForKey)
    {
        return;
    }

    uint16_t instruction = Fetch();
    PC += 2;

    uint8_t X = instruction >> 8 & 0x0F;
    uint8_t Y = instruction >> 4 & 0x0F;
    uint8_t N = instruction & 0x0F;
    uint8_t NN = instruction & 0xFF;
    uint16_t NNN = instruction & 0x0FFF;

    switch (instruction)
    {
    case 0x00E0:
        display.Clear();
        break;

    case 0x00EE:
        PC = stack.Pop();
        break;
    }

    uint8_t cmd = instruction >> 12;
    switch (cmd)
    {
    case 0x0:
        break;

    case 0x1:
        PC = NNN;
        break;

    case 0x2:
        stack.Push(PC);
        PC = NNN;
        break;

    case 0x3:
        if (reg.V[X] == NN)
        {
            PC += 2;
        }
        break;

    case 0x4:
        if (reg.V[X] != NN)
        {
            PC += 2;
        }
        break;

    case 0x5:
        if (reg.V[X] == reg.V[Y])
        {
            PC += 2;
        }
        break;

    case 0x9:
        if (reg.V[X] != reg.V[Y])
        {
            PC += 2;
        }
        break;

    case 0x6:
        reg.V[X] = NN;
        break;

    case 0x7:
        reg.V[X] += NN;
        break;

    case 0x8:
    {
        uint8_t opcode = N;
        switch (opcode)
        {
        case 0x0:
            reg.V[X] = reg.V[Y];
            break;

        case 0x1:
            reg.V[X] |= reg.V[Y];
            break;

        case 0x2:
            reg.V[X] &= reg.V[Y];
            break;

        case 0x3:
            reg.V[X] ^= reg.V[Y];
            break;

        case 0x4:
            reg.V[0xF] = (reg.V[X] + reg.V[Y] > 255) ? 1 : 0;

            reg.V[X] += reg.V[Y];
            break;

        case 0x5:
            reg.V[0xF] = (reg.V[X] >= reg.V[Y]) ? 1 : 0;

            reg.V[X] -= reg.V[Y];
            break;

        case 0x7:
            reg.V[0xF] = (reg.V[Y] >= reg.V[X]) ? 1 : 0;

            reg.V[X] = reg.V[Y] - reg.V[X];
            break;

        case 0x6:
            reg.V[0xF] = reg.V[X] & 0b00000001;
            reg.V[X] = reg.V[X] >> 1;

            // TODO: configurable
            // reg.V[0xF] = reg.V[Y] & 0b00000001;
            // reg.V[X] = reg.V[Y] >> 1;
            break;

        case 0xE:
            reg.V[0xF] = reg.V[X] >> 7;
            reg.V[X] = reg.V[X] << 1;

            // TODO: configurable
            // reg.V[0xF] = reg.V[Y] >> 7;
            // reg.V[X] = reg.V[Y] << 1;
            break;
        }
        break;
    }

    case 0xA:
        reg.I = NNN;
        break;

    case 0xB:
        PC = NNN + reg.V[0];
        break;

    case 0xC:
        reg.V[X] = rand() & NN;
        break;

    case 0xD:
    {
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

    case 0xE:
    {
        uint8_t type = NN;
        switch (type)
        {
        case 0x9E:
            if (keyboard[reg.V[X]])
            {
                PC += 2;
            }
            break;
        case 0xA1:
            if (!keyboard[reg.V[X]])
            {
                PC += 2;
            }
            break;
        }
        break;
    }

    case 0xF:
    {
        uint8_t type = NN;
        switch (type)
        {
        case 0x07:
            reg.V[X] = timer.delay;
            break;

        case 0x15:
            timer.delay = reg.V[X];
            break;

        case 0x18:
            timer.sound = reg.V[X];
            break;

        case 0x1E:
            reg.I += reg.V[X];
            break;

        case 0x0A:
            waitForKey = true;
            waitingRegister = X;
            break;

        case 0x29:
            reg.I = FONT_ADDRESS + (reg.V[X] * 5);
            break;

        case 0x33:
        {
            uint8_t remain = reg.V[X];

            uint8_t value = 0;
            while (remain >= 100)
            {
                remain -= 100;
                ++value;
            }
            memory.SetAt(reg.I, value);

            value = 0;
            while (remain >= 10)
            {
                remain -= 10;
                ++value;
            }
            memory.SetAt(reg.I + 1, value);

            value = 0;
            while (remain >= 1)
            {
                remain -= 1;
                ++value;
            }
            memory.SetAt(reg.I + 2, value);
            break;
        }

        case 0x55:
            for (uint8_t i = 0; i <= X; ++i)
            {
                memory.SetAt(reg.I + i, reg.V[i]);
            }
            // reg.I += X + 1;
            break;

        case 0x65:
            for (uint8_t i = 0; i <= X; ++i)
            {
                reg.V[i] = memory.GetAt(reg.I + i);
            }
            // reg.I += X + 1;
            break;
        }
    }
    }
}

bool Chip8::IsWaitForKey() const
{
    return waitForKey;
}

void Chip8::UnwaitForKey(uint8_t keycode)
{
    reg.V[waitingRegister] = keycode;
    waitForKey = false;
}

void Chip8::TimerTick()
{
    timer.DecrementDelayValue();
    timer.DecrementSoundValue();
}

bool Chip8::IsPlaySound() const
{
    return timer.sound > 0;
}
