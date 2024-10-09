#pragma once

#include "../Engine/core_engine.hpp"

namespace Editor
{
	class EditorHelper
	{
		public:
			EditorHelper() :
				showFileFinder_(false),
				showTextInput_(false),
				headerName_(),
				path_(),
				extension_(),
				buffer_(),
				callback_()
			{
				
			}

			void UseFileFinder(std::string const& headerName, std::string const& path, 
				std::string const& extension, std::function<void(std::string const&)> const& callback)
			{
				showTextInput_ = false;
				showFileFinder_ = true;
				headerName_ = headerName;
				path_ = path;
				extension_ = extension;
				callback_ = callback;
			}

			void UseTextInput(std::string const& headerName, std::function<void(std::string const&)> const& callback)
			{
				showFileFinder_ = false;
				showTextInput_ = true;
				headerName_ = headerName;
				callback_ = callback;
				buffer_.clear();
			}

			void ShowAll()
			{
				ShowFileFinder();
				ShowTextInput();
			}

			void ShowTextInput()
			{
				if (showTextInput_ == false) return;

				ImGui::SetNextWindowSize(ImVec2(200, 80), ImGuiCond_Always);
				ImGui::Begin(headerName_.c_str(), &showTextInput_, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoCollapse);
				
				ImGui::InputText("Input", &buffer_);

				if (ImGui::Button("Save")) 
				{
					if (buffer_.empty() == false) 
					{ 						
						showTextInput_ = false;
						callback_(buffer_);	
					}
				}

				ImGui::End();
			}

			void ShowFileFinder()
			{
				if (showFileFinder_ == false) return;

				ImGui::SetNextWindowSize(ImVec2(200, 300), ImGuiCond_Always);
				ImGui::Begin(headerName_.c_str(), &showFileFinder_, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoCollapse);

				std::vector<std::string> files;

				for (std::filesystem::directory_entry const& entry : std::filesystem::directory_iterator(path_))
				{
					if (entry.is_regular_file() == true)
					{
						std::string filename = entry.path().filename().string();

						if (entry.path().extension() == extension_)
						{
							files.push_back(entry.path().filename().string());
						}
					}
				}

				for (std::string const& file : files)
				{
					if (ImGui::Selectable(file.c_str()))
					{
						showFileFinder_ = false;
						callback_(file.substr(0, file.find_last_of('.')));
					}
				}

				ImGui::End();
			}

		private:
			// Toggles
			bool showFileFinder_;
			bool showTextInput_;

			// Header Name
			std::string headerName_;

			// File Finder
			std::string path_;
			std::string extension_;
			
			// Input
			std::string buffer_;

			// Generic Callback
			std::function<void(std::string const&)> callback_;
	};
}