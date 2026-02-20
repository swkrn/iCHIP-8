#include "core/chip8.hh"
#include "core/const.hh"

#include <SDL2/SDL.h>
#include <SDL_audio.h>
#include <SDL_events.h>
#include <SDL_scancode.h>
#include <SDL_timer.h>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

const int WINDOW_SCALE = 15;
const int WINDOW_WIDTH = SCREEN_WIDTH * WINDOW_SCALE;
const int WINDOW_HEIGHT = SCREEN_HEIGHT * WINDOW_SCALE;

void my_audio_callback(void* userdata, Uint8* stream, int length)
{
	Sint16* samples = (Sint16*) stream;
	int sample_count = length / sizeof(Sint16);

	for (int i = 0; i < sample_count; ++i)
	{
		samples[i] = rand() % 30000; // white noise
	}
}

int main()
{
    Chip8 chip8;
    chip8.LoadRom("roms/space_invaders.ch8");

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Init(SDL_INIT_AUDIO);


 //    SDL_AudioSpec spec = {0};
	// spec.freq = 44100;
	// spec.format = AUDIO_S16SYS;
	// spec.channels = 1;
	// spec.samples = 4096;
	// spec.callback = my_audio_callback;
	// SDL_AudioDeviceID device_id = SDL_OpenAudioDevice(NULL, 0, &spec, NULL, 0);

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

    bool *pixels = chip8.GetSceenPixels();

    SDL_Rect squareRect;
    squareRect.w = WINDOW_SCALE;
    squareRect.h = WINDOW_SCALE;

    bool ticking = true;
#if defined (DEBUG)
    ticking = false;
#endif

    uint32_t lastCpuTime = SDL_GetTicks();
    uint32_t lastTimerTime = SDL_GetTicks();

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
            case SDL_KEYUP:
            {
                bool pressed = (event.type == SDL_KEYDOWN);
                switch (event.key.keysym.scancode)
                {
                    case SDL_SCANCODE_1:
                        chip8.keyboard[0x1] = pressed;
                        break;
                    case SDL_SCANCODE_2:
                        chip8.keyboard[0x2] = pressed;
                        break;
                    case SDL_SCANCODE_3:
                        chip8.keyboard[0x3] = pressed;
                        break;
                    case SDL_SCANCODE_4:
                        chip8.keyboard[0xC] = pressed;
                        break;

                    case SDL_SCANCODE_Q:
                        chip8.keyboard[0x4] = pressed;
                        break;
                    case SDL_SCANCODE_W:
                        chip8.keyboard[0x5] = pressed;
                        break;
                    case SDL_SCANCODE_E:
                        chip8.keyboard[0x6] = pressed;
                        break;
                    case SDL_SCANCODE_R:
                        chip8.keyboard[0xD] = pressed;
                        break;

                    case SDL_SCANCODE_A:
                        chip8.keyboard[0x7] = pressed;
                        break;
                    case SDL_SCANCODE_S:
                        chip8.keyboard[0x8] = pressed;
                        break;
                    case SDL_SCANCODE_D:
                        chip8.keyboard[0x9] = pressed;
                        break;
                    case SDL_SCANCODE_F:
                        chip8.keyboard[0xE] = pressed;
                        break;

                    case SDL_SCANCODE_Z:
                        chip8.keyboard[0xA] = pressed;
                        break;
                    case SDL_SCANCODE_X:
                        chip8.keyboard[0x0] = pressed;
                        break;
                    case SDL_SCANCODE_C:
                        chip8.keyboard[0xB] = pressed;
                        break;
                    case SDL_SCANCODE_V:
                        chip8.keyboard[0xF] = pressed;
                        break;

                    default:
                        break;
                }
            }
            }
        }

        uint32_t now = SDL_GetTicks();
        if (ticking)
        {
            if ((now - lastCpuTime) > (1000 / CPU_HZ))
            {
                chip8.Tick();
                lastCpuTime = now;
            }
            if ((now - lastTimerTime) > (1000 / TIMER_HZ))
            {
                chip8.TimerTick();
                lastTimerTime = now;
            }
        }

        // SDL_PauseAudioDevice(device_id, chip8.IsPlaySound() ? 0 : 1);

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

    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
