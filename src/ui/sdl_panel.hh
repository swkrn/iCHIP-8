#pragma once

#include "core/chip8.hh"

#include <SDL2/SDL.h>
#include <SDL_render.h>
#include <wx/wx.h>

class SDLPanel : public wxPanel
{
    public:
        SDLPanel(wxWindow *parent, Chip8 &chip8);
        ~SDLPanel();

        void Render();

    private:
        Chip8 &chip8;

        SDL_Window *sdlWindow = nullptr;
        SDL_Renderer *renderer = nullptr;
};
