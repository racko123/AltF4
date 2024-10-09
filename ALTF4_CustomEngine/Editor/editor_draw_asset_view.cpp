#include "core_editor.hpp"

void Editor::GameEditor::DrawAssetView()
{
    static std::filesystem::path selectedFilePath;
    static std::string fileContent;

    ImGui::Begin("Asset View", nullptr, ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoCollapse);

    ImGui::BeginChild("Asset List", ImVec2(250, 0), true);

    for (std::filesystem::directory_entry const& entry : std::filesystem::recursive_directory_iterator("Assets"))
    {
        if (entry.is_regular_file())
        {
            if (ImGui::Selectable(entry.path().filename().string().c_str(), selectedFilePath == entry.path()))
            {
                selectedFilePath = entry.path();

                if (selectedFilePath.extension() == ".json")
                {
                    std::ifstream file(selectedFilePath);
                    if (file.is_open())
                    {
                        fileContent.assign((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
                    }
                }
                else
                {
                    fileContent.clear();
                }
            }
        }
    }

    ImGui::EndChild();

    // Right side of the asset view
    ImGui::SameLine();
    ImGui::BeginChild("Preview", ImVec2(0, 0), true);

    if (!selectedFilePath.empty())
    {
        ImGui::Text("Preview of: %s", selectedFilePath.filename().string().c_str());

        std::uintmax_t fileSize = std::filesystem::file_size(selectedFilePath);
        ImGui::Text("File Size: %lld bytes", static_cast<long long>(fileSize));

        if (selectedFilePath.extension() == ".json")
        {
            ImGui::InputTextMultiline("##jsonEditor", &fileContent[0], fileContent.size() + 1, 
                ImVec2(-FLT_MIN, ImGui::GetTextLineHeight() * 16),
                ImGuiInputTextFlags_AllowTabInput);

            if (ImGui::Button("Save Changes"))
            {
                std::ofstream jsonFile(selectedFilePath);

                if (jsonFile.is_open())
                {
                    jsonFile << fileContent;
                    jsonFile.close();
                    Window::Console::Log("Saved changes to " + selectedFilePath.string());
                }
            }
        }
        else
        {
            ImGui::Text("No preview available for this file type.");
        }
    }
    else
    {
        ImGui::Text("No file selected.");
    }

    ImGui::EndChild();
    ImGui::End();
}