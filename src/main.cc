#include "core/chip8.hh"
#include "core/const.hh"

#include <SDL2/SDL.h>
#include <SDL_audio.h>
#include <SDL_events.h>
#include <SDL_scancode.h>
#include <SDL_timer.h>
#include <wx/wx.h>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "ui/ichip8.hh"

wxIMPLEMENT_APP(ICHIP8);

const int WINDOW_SCALE = 15;
const int WINDOW_WIDTH = SCREEN_WIDTH * WINDOW_SCALE;
const int WINDOW_HEIGHT = SCREEN_HEIGHT * WINDOW_SCALE;

const int FPS = 60;

const uint8_t keymaps[] =
{
    [SDL_SCANCODE_1] = 0x1,
    [SDL_SCANCODE_2] = 0x2,
    [SDL_SCANCODE_3] = 0x3,
    [SDL_SCANCODE_4] = 0xC,

    [SDL_SCANCODE_Q] = 0x4,
    [SDL_SCANCODE_W] = 0x5,
    [SDL_SCANCODE_E] = 0x6,
    [SDL_SCANCODE_R] = 0xD,

    [SDL_SCANCODE_A] = 0x7,
    [SDL_SCANCODE_S] = 0x8,
    [SDL_SCANCODE_D] = 0x9,
    [SDL_SCANCODE_F] = 0xE,

    [SDL_SCANCODE_Z] = 0xA,
    [SDL_SCANCODE_X] = 0x0,
    [SDL_SCANCODE_C] = 0xB,
    [SDL_SCANCODE_V] = 0xF,
};

void my_audio_callback(void* userdata, Uint8* stream, int length)
{
    Sint16* samples = (Sint16*)stream;
    int sample_count = length / sizeof(Sint16);

    static double phase = 0.0;
    const double frequency = 440.0;
    const double sample_rate = 44100.0;
    const Sint16 amplitude = 10000;

    for (int i = 0; i < sample_count; ++i)
    {
        samples[i] = (Sint16)(amplitude * sin(phase));
        phase += 2.0 * M_PI * frequency / sample_rate;
        if (phase >= 2.0 * M_PI)
            phase -= 2.0 * M_PI;
    }
}

int not_used(int argc, char** argv)
{
    // wxEntryStart(argc, argv);
    // wxTheApp->CallOnInit();
    // wxTheApp->OnRun();
    // wxTheApp->OnExit();
    // wxEntryCleanup();
    // return 0;

    Chip8 chip8;
    chip8.LoadRom("roms/br8kout.ch8");

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Init(SDL_INIT_AUDIO);


    SDL_AudioSpec spec = {0};
	spec.freq = 44100;
	spec.format = AUDIO_S16SYS;
	spec.channels = 1;
	spec.samples = 4096;
	spec.callback = my_audio_callback;
	SDL_AudioDeviceID device_id = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);


    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);

    SDL_Window* window = SDL_CreateWindow(
        "iCHIP-8",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_OPENGL
    );

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    bool *pixels = chip8.GetScreenPixels();

    SDL_Rect squareRect;
    squareRect.w = WINDOW_SCALE;
    squareRect.h = WINDOW_SCALE;

    bool ticking = true;
#if defined (DEBUG)
    ticking = false;
#endif

    uint32_t lastCpuTime = SDL_GetTicks();
    uint32_t lastTimerTime = SDL_GetTicks();
    uint32_t lastFpsTime = SDL_GetTicks();

    bool running = true;
    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL2_ProcessEvent(&event);

            switch (event.type)
            {
            case SDL_QUIT:
                running = false;
                break;

            case SDL_KEYDOWN:
                if (chip8.IsWaitForKey())
                {
                    SDL_Scancode scancode = event.key.keysym.scancode;
                    chip8.UnwaitForKey(keymaps[scancode]);
                }
            case SDL_KEYUP:
            {
                SDL_Scancode scancode = event.key.keysym.scancode;
                bool pressed = (event.type == SDL_KEYDOWN);

                chip8.keyboard[keymaps[scancode]] = pressed;
            }
            }
        }

        uint32_t now = SDL_GetTicks();
        if (ticking)
        {
            if ((now - lastCpuTime) > (1000 / CPU_HZ))
            {
                lastCpuTime = now;
                chip8.Tick();
            }
            if ((now - lastTimerTime) > (1000 / TIMER_HZ))
            {
                lastTimerTime = now;
                chip8.TimerTick();
            }
        }

        SDL_PauseAudioDevice(device_id, chip8.IsPlaySound() ? 0 : 1);

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

#if defined (DEBUG)
        ImGui::Begin("Debug");
        if (ImGui::Button((ticking) ? "Stop" : "Resume"))
        {
            ticking = !ticking;
        }
        if (!ticking)
        {
            if (ImGui::Button("Step"))
            {
                chip8.Tick();
            }
        }
        ImGui::End();

        chip8.Debug_UI();
#endif

        ImGui::Render();

        if ((now - lastFpsTime) > (1000 / FPS))
        {
            lastFpsTime = now;

            SDL_RenderClear(renderer);
            for (int y = 0; y < SCREEN_HEIGHT; ++y)
            {
                for (int x = 0; x < SCREEN_WIDTH; ++x)
                {
                    squareRect.x = x * WINDOW_SCALE;
                    squareRect.y = y * WINDOW_SCALE;

                    if (pixels[(y * SCREEN_WIDTH) + x])
                    {
                        SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF); // white
                    }
                    else
                    {
                        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF); // black
                    }
                    SDL_RenderFillRect(renderer, &squareRect);
                }
            }

            ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
            SDL_RenderPresent(renderer);
        }
    }

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
