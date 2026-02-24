#include "sdl_panel.hh"

#include "core/const.hh"

#include <SDL.h>
#include <SDL_render.h>
#include <SDL_video.h>

SDLPanel::SDLPanel(wxWindow* parent, Chip8 &chip8)
    : wxPanel(parent, wxID_ANY),
      chip8{chip8}
{
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Init(SDL_INIT_AUDIO);

    void *handle = (void *)GetHandle();

    sdlWindow = SDL_CreateWindowFrom(handle);
    renderer = SDL_CreateRenderer(sdlWindow, -1, SDL_RENDERER_ACCELERATED);
}

SDLPanel::~SDLPanel()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(sdlWindow);
    SDL_Quit();
}

void SDLPanel::Render()
{
    bool *framebuf = chip8.GetScreenPixels();

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    int panelWidth, panelHeight;
    SDL_GetRendererOutputSize(renderer, &panelWidth, &panelHeight);

    const int pixelWidth = panelWidth / SCREEN_WIDTH;
    const int pixelHeight = panelHeight / SCREEN_HEIGHT;

    SDL_Rect squareRect;
    squareRect.w = pixelWidth;
    squareRect.h = pixelHeight;

    for (int y = 0; y < SCREEN_HEIGHT; ++y)
    {
        for (int x = 0; x < SCREEN_WIDTH; ++x)
        {
            squareRect.x = x * pixelWidth;
            squareRect.y = y * pixelHeight;

            if (framebuf[(y * SCREEN_WIDTH) + x])
            {
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // white
                SDL_RenderFillRect(renderer, &squareRect);
            }

        }
    }

    SDL_RenderPresent(renderer);
}
