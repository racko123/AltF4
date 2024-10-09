#include "core_editor.hpp"

void Editor::GameEditor::DrawGameView()
{
	ImGui::SetWindowSize(ImVec2(static_cast<float>(Window::GLFWApplication::windowHeight),
		static_cast<float>(Window::GLFWApplication::windowWidth)), ImGuiCond_FirstUseEver);

	ImGui::Begin("Game View", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar);

	ImVec2 availableSize = ImGui::GetContentRegionAvail();

	float newWidth = availableSize.x;
	float newHeight = availableSize.x / static_cast<float>(Window::GLFWApplication::windowAspectRatio);

	if (newHeight > availableSize.y) 
	{
		newHeight = availableSize.y;
		newWidth = availableSize.y * static_cast<float>(Window::GLFWApplication::windowAspectRatio);
	}

	ImVec2 windowSize(newWidth, newHeight);

	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Controls"))
		{
			if (currentGameState == GameState::Stopped)
			{
				if (ImGui::MenuItem("Play"))
				{
					gameEngine->LoadLevel(currentScene);
					currentGameState = GameState::Playing;
				}
			}
			else
			{
				if (currentGameState == GameState::Paused)
				{
					if (ImGui::MenuItem("Resume"))
					{
						currentGameState = GameState::Playing;
					}
				}
				else if (currentGameState == GameState::Playing)
				{
					if (ImGui::MenuItem("Pause"))
					{
						currentGameState = GameState::Paused;
					}
				}

				if (ImGui::MenuItem("Stop"))
				{
					currentGameState = GameState::Stopped;
				}
			}

			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Level"))
		{
			if (ImGui::MenuItem("Save Level"))
			{
				Engine::GameEngine* enginePtr = gameEngine.get();
				editorHelper.UseTextInput("Save As",
					[enginePtr](std::string const& fileName)
					{
						enginePtr->SaveLevel(fileName);
					});
			}

			if (ImGui::MenuItem("Load Level"))
			{
				Engine::GameEngine* enginePtr = gameEngine.get();
				editorHelper.UseFileFinder("Level", "Assets/Levels", ".json",
					[enginePtr](std::string const& fileName)
					{
						enginePtr->LoadLevel(fileName);
					});
			}

			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Others"))
		{
			if (ImGui::MenuItem("Close Editor And Run Game"))
			{
				gameEngine->LoadLevel(currentScene);
				SetGameMode(Editor::GameMode::Standalone);
			}

			ImGui::EndMenu();
		}

		ImGui::EndMenuBar();
	}

	ImGui::Image(reinterpret_cast<ImTextureID>(static_cast<uintptr_t>(texture)),
		ImVec2(windowSize.x, windowSize.y), ImVec2(0, 1), ImVec2(1, 0));

	// Faded Overlay when the game view is paused or stopped
	if (currentGameState == GameState::Paused || currentGameState == GameState::Stopped) 
	{
		ImDrawList* drawList = ImGui::GetWindowDrawList();

		ImVec2 overlayPosition = ImGui::GetWindowPos();
		ImVec2 overlaySize = ImGui::GetWindowSize();

		drawList->AddRectFilled(overlayPosition, 
			ImVec2(overlayPosition.x + overlaySize.x, overlayPosition.y + overlaySize.y),
			IM_COL32(0, 0, 0, 200));

		std::string textOverlay = (currentGameState == GameState::Paused) ? "Game Paused" : "Game Stopped";

		ImGui::SetCursorPos(ImVec2(overlaySize.x * 0.5f - ImGui::CalcTextSize(textOverlay.c_str()).x * 0.5f,
			overlaySize.y * 0.5f - ImGui::CalcTextSize(textOverlay.c_str()).y * 0.5f));
		ImGui::Text(textOverlay.c_str());
	}

	ImGui::End();
}