#include "core_editor.hpp"

void Editor::GameEditor::DrawConsole()
{
    ImGui::Begin("Console");

    ImGui::BeginChild("ConsoleOutput", ImVec2(0, -ImGui::GetFrameHeightWithSpacing()), true);

    for (std::string const& message : Window::Console::GetLogs())
    {
        ImGui::Text("%s", message.c_str());
    }

    ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();
    ImGui::End();
}