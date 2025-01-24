/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_editor.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of core editor for the custom engine.
\log		11/10/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __CORE_EDITOR__ 
#define __CORE_EDITOR__

//===================//
//	HEADER
//===================//

// Pre-compiled headers for the core editor
#include "../Engine/core_engine.hpp"

// Provide the game view buffer reference
#include "game_view_buffer.hpp"

// Provides the helper class to find files
#include "editor_file_finder.hpp"

// Provides the helper class to show errors
#include "editor_error_popup.hpp"

// Provides the helper class to accumulate changes
#include "change_history.hpp"

//===================//
//	DECLARATIONS
//===================//

namespace Editor
{
	// represents the type of gizmo for the editor
	enum class GizmoType
	{
		Translation,
		Scaling,
		Rotation
	};

	class GameEditor
	{
		public:
			// Parameterised constructor to handle dependencies
			GameEditor(GameViewBuffer& gameViewBuffer, Engine::GameEngine& gameEngine, Window::ImGuiHelper& imguiHelper)
				: fileFinder_(), selectedIdentifier_(SIZE_MAX), gameViewBuffer_(gameViewBuffer),
				gameEngine_(gameEngine), imguiHelper_(imguiHelper), changeHistory_(gameEngine) {}

			// Draw the GUI
			void DrawEditorGUI();
	
			// Initialise Drop Feature
			void InitialiseFileDropCallback();
			static void FileDropCallback(GLFWwindow* window, int count, const char** paths);

		protected:
			// Functions to draw each element of the GUI
			void DrawAssetView();
			void DrawSceneHierachy();
			void DrawLayerEditor();
			void DrawPrefabList();
			void DrawInspector();
			void DrawSceneView();
			void DrawGameView();
			void DrawConsole();
			void DrawDiagonostic();
			void DisplayDirectoryTree(std::filesystem::path const& directory, std::string const& fileExtensions, 
				std::filesystem::path& selectedFilePath, std::string& fileContent);

			// Preset Flags
			// Name is based on ImGuiWindowFlags
			ImGuiWindowFlags const CustomWindowFlags_Default =
				ImGuiWindowFlags_NoMove |
				ImGuiWindowFlags_AlwaysAutoResize |
				ImGuiWindowFlags_NoCollapse;
			
			// NOTE: You MUST implement the MenuBar if you choose
			// this option
			ImGuiWindowFlags const CustomWindowFlags_MenuBar =
				ImGuiWindowFlags_NoMove |
				ImGuiWindowFlags_AlwaysAutoResize |
				ImGuiWindowFlags_NoCollapse |
				ImGuiWindowFlags_MenuBar;

			// Uncheck if you want to move windows
			// ImGuiWindowFlags const CustomWindowFlags_Default = ImGuiWindowFlags_None;
			// ImGuiWindowFlags const CustomWindowFlags_MenuBar = ImGuiWindowFlags_MenuBar;

			// Filter for characters that can be serialised as file names
			// Use Case: ImGui::InputText("##", &string, ImGuiInputTextFlags_CallbackCharFilter, FileNameFilter));
			static int FileNameFilter(ImGuiInputTextCallbackData* data);

		private:
			// Helper class to store change history
			ChangeHistory changeHistory_;

			// Helper class to find files
			EditorFileFinder fileFinder_;

			// Helper class to show error pop ups
			ErrorPopUpHelper errorPopUp_;

			// Selected identifier
			size_t selectedIdentifier_;

			// Selected layer in the editor
			std::string selectedLayer;

			// Current Grid Snap
			// default should be zero
			int currentGridSnapValue_ = 0;

			// Accumulated change for snapping
			Vector2D currentGridChange_ = Vector2D(0, 0);

			// Current Gizmo for Scene View
			GizmoType currentGizmoSelected_ = GizmoType::Translation;

			// Game View Buffer reference
			GameViewBuffer& gameViewBuffer_;

			// Game Engine reference
			Engine::GameEngine& gameEngine_;

			// Imgui helper reference
			Window::ImGuiHelper& imguiHelper_;
	};
}

#endif // __CORE_EDITOR__