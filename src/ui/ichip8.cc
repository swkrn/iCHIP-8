#include "ichip8.hh"

#include "core/const.hh"
#include "sdl_panel.hh"
#include "ui/keyboard.hh"

#include <wx/wx.h>
#include <wx/button.h>
#include <SDL.h>

bool ICHIP8::OnInit()
{
    MainFrame *frame = new MainFrame(chip8);

    frame->Show(true);
    return true;
}

MainFrame::MainFrame(Chip8 &chip8)
    : wxFrame(nullptr, wxID_ANY, "iCHIP-8"),
      chip8{chip8},
      keyboard{chip8}
{
    panel = new SDLPanel(this, chip8);

    Bind(wxEVT_IDLE, &MainFrame::OnIdle, this);
    Bind(wxEVT_SIZE, &MainFrame::OnResize, this);

    loadRomButton = new wxButton(this, wxID_ANY, "Load ROM");
    loadRomButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent &event)
        {
            wxFileDialog openFileDialog(
                this,
                "Select Chip-8 Rom",
                wxEmptyString,
                wxEmptyString,
                "Chip-8 files (*.ch8)|*.ch8",
                wxFD_OPEN | wxFD_FILE_MUST_EXIST
            );

            if (openFileDialog.ShowModal() == wxID_CANCEL)
                return;

            wxString path = openFileDialog.GetPath();
            this->chip8.LoadRom(path.ToStdString());

            loadRomButton->Hide();
        });
}

void MainFrame::OnIdle(wxIdleEvent& event)
{
    uint32_t now =  SDL_GetTicks();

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

    if ((now - lastFpsTime) > (1000 / 60))
    {
        lastFpsTime = now;
        panel->Render();
    }

    keyboard.Poll();

    event.RequestMore();
}

void MainFrame::OnResize(wxSizeEvent& event)
{
    wxSize size = event.GetSize();

    int width = size.GetWidth();
    int height = width * ((float)SCREEN_HEIGHT / SCREEN_WIDTH);

    SetSize(width, height);

    event.Skip();
}
