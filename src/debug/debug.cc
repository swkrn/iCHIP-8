#include "core/chip8.hh"
#include "imgui.h"

void Chip8::DebugUI()
{
    ImGui::Text("PC: %d", PC);
    ImGui::Text("Instruction: 0x%04X", Fetch());
}
