#pragma once

#include "sdl_panel.hh"

#include <SDL2/SDL.h>
#include <wx/wx.h>

#include "core/chip8.hh"
#include "ui/keyboard.hh"

class ICHIP8 : public wxApp
{
    public:
        virtual bool OnInit();
        Chip8 chip8;
};

class MainFrame : public wxFrame
{
    public:
        MainFrame(Chip8 &chip8);

    private:
        void OnIdle(wxIdleEvent& event);
        void OnResize(wxSizeEvent& event);

        Chip8 &chip8;
        SDLPanel* panel;

        wxButton *loadRomButton;

        Keybaord keyboard;

        uint32_t lastCpuTime = SDL_GetTicks();
        uint32_t lastTimerTime = SDL_GetTicks();
        uint32_t lastFpsTime = SDL_GetTicks();
};
