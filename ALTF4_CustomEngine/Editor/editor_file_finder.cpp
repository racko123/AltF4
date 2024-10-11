/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		editor_file_finder.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains definitions of the helper class EditorFileFinder to find
            a file from a directory through a GUI pop up interface.
\log		11/10/24 - Create file
*/
//========================================================================================//

//===================//
//	HEADER
//===================//

// Main header
#include "editor_file_finder.hpp"

//===================//
//	DEFINTIONS
//===================//

void Editor::EditorFileFinder::UseFileFinder(std::string const& headerName, std::string const& path, 
    std::string const& extension, std::function<void(const std::string&)> const& callback)
{
    showFileFinder_ = true;
    headerName_ = headerName;
    path_ = path;
    extension_ = extension;
    callback_ = callback;
}

void Editor::EditorFileFinder::DrawFileFinder()
{
    if (!showFileFinder_) return;

    ImGui::SetNextWindowSize(ImVec2(200, 300), ImGuiCond_Always);

    ImGui::Begin(headerName_.c_str(), &showFileFinder_, 
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoDocking | 
        ImGuiWindowFlags_NoCollapse);

    std::vector<std::string> files;
    for (std::filesystem::directory_entry const& entry : std::filesystem::directory_iterator(path_))
    {
        if (entry.is_regular_file() && entry.path().extension() == extension_)
        {
            files.push_back(entry.path().filename().string());
        }
    }

    for (const std::string& file : files)
    {
        if (ImGui::Selectable(file.c_str()))
        {
            showFileFinder_ = false;
            callback_(file.substr(0, file.find_last_of('.')));
        }
    }

    ImGui::End();
}