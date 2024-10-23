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

//===================//
//	DECLARATIONS
//===================//

namespace Editor
{
	class GameEditor
	{
		public:
			// Parameterised constructor to handle dependencies
			GameEditor(GameViewBuffer& gameViewBuffer, Engine::GameEngine& gameEngine, Window::ImGuiHelper& imguiHelper)
				: fileFinder_(), selectedGameObject_(SIZE_MAX), gameViewBuffer_(gameViewBuffer),
				gameEngine_(gameEngine), imguiHelper_(imguiHelper) {}

			// Draw the GUI
			void DrawEditorGUI();

		protected:
			// Functions to draw each element of the GUI
			void DrawAssetView();
			void DrawSceneHierachy();
			void DrawPrefabList();
			void DrawPrefabEditor();
			void DrawInspector();			
			void DrawSceneView();
			void DrawGameView();
			void DrawConsole();
			void DrawDiagonostic();
			
			// Functions to draw each sub element of the GUI
			// Do not call this function directly without ImGui::Start or ImgUI::End
			template<typename T>
			void DrawSubComponentHeader(std::string const& componentName, void (GameEditor::*function)(T&));

			void DrawSubTransformComponent(Engine::TransformComponent& component);
			void DrawSubPhysicsComponent(Engine::PhysicsComponent& component);
			void DrawSubCollisionComponent(Engine::CollisionComponent& component);
			void DrawSubTextureComponent(Engine::TextureComponent& component);
			void DrawSubColorComponent(Engine::ColorComponent& component);
			void DrawSubLogicComponent(Engine::LogicComponent& component);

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
			// Helper class to find files
			EditorFileFinder fileFinder_;

			// Selected identifier
			size_t selectedGameObject_;
			std::string selectedPrefab_;

			// Game View Buffer reference
			GameViewBuffer& gameViewBuffer_;

			// Game Engine reference
			Engine::GameEngine& gameEngine_;

			// Imgui helper reference
			Window::ImGuiHelper& imguiHelper_;
	};
}

//===================//
//	DEFINITIONS
//===================//

template<typename T>
void Editor::GameEditor::DrawSubComponentHeader(std::string const& componentName, void (GameEditor::* function)(T&))
{
	Engine::GameObjectData& data = gameEngine_.GetGameObjectManager().GetGameObjectData(selectedGameObject_);
	if (gameEngine_.GetGameObjectManager().IsComponentActive<T>(selectedGameObject_) == false)
	{
		if (data.isInstancedFromPrefab == false)
		{
			std::string addText = "Add " + componentName;
			if (ImGui::Button(addText.c_str()))
			{
				gameEngine_.GetGameObjectManager().AddComponent<T>(selectedGameObject_);
			}
		}
		return;
	}

	if (ImGui::CollapsingHeader(componentName.c_str()))
	{
		T& component = gameEngine_.GetGameObjectManager().GetComponent<T>(selectedGameObject_);
		(this->*function)(component);

		if (data.isInstancedFromPrefab == false)
		{
			std::string removeText = "Remove " + componentName;
			if (ImGui::Button(removeText.c_str()))
			{
				gameEngine_.GetGameObjectManager().RemoveComponent<T>(selectedGameObject_);
			}
		}
	}
}

#endif // __CORE_EDITOR__