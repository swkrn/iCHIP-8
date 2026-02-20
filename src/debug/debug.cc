#include "core/chip8.hh"
#include "core/const.hh"
#include "core/memory.hh"
#include "imgui.h"

void Chip8::Debug_UI()
{
    ImGui::Begin("CPU");
    ImGui::Text("PC: %d", PC);
    ImGui::Text("Instruction: 0x%04X", Fetch());
    ImGui::End();

    ImGui::Begin("Keyboard");
    if (ImGui::BeginTable("Keyboard", 2))
    {
        ImGui::TableSetupColumn("Key");
        ImGui::TableSetupColumn("Pressed");
        ImGui::TableHeadersRow();

        for (uint8_t key = 0; key < 16; ++key)
        {
            ImGui::TableNextRow();

            ImGui::TableNextColumn();
            ImGui::Text("%X", key);

            ImGui::TableNextColumn();
            ImGui::Text(keyboard[key] ? "true": "false");
        }

        ImGui::EndTable();
    }
    ImGui::End();

    memory.Debug_UI();
}

void Memory::Debug_UI()
{
    ImGui::Begin("Memory");

    if (ImGui::BeginTable("Keyboard", 2))
    {
        ImGui::TableSetupColumn(hexAddr ? "Addr (Hex)" : "Addr (Dec)");
        ImGui::TableSetupColumn(hexValue ? "Value (Hex)" : "Value (Dec)");
        ImGui::TableHeadersRow();

        for (int col = 0; col < ImGui::TableGetColumnCount(); ++col)
        {
            if (ImGui::TableGetColumnFlags(col) & ImGuiTableColumnFlags_IsHovered)
            {
                if (ImGui::IsMouseClicked(0))
                {
                    if (col == 0)
                        hexAddr = !hexAddr;
                    if (col == 1)
                        hexValue = !hexValue;
                }
            }
        }

        for (uint16_t addr = 0; addr < MEMORY_SIZE; ++addr)
        {
            ImGui::TableNextRow();

            ImGui::TableNextColumn();
            ImGui::Text(hexAddr ? "%04x" : "%d", addr);

            ImGui::TableNextColumn();
            ImGui::Text(hexValue ? "%02x" : "%d", ram[addr]);
        }

        ImGui::EndTable();
    }

    ImGui::End();
}
