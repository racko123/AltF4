/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		scene_manager.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains definitions of the scene manager to handle the saving and
			loading of scenes.
\log		11/10/24 - Create file
*/
//========================================================================================//

//===================//
//	HEADER
//===================//

// Main header
#include "scene_manager.hpp"

//===================//
//	DEFINITIONS
//===================//

void Engine::SceneManager::SetScene(std::string scene)
{
	previousScene = currentScene;
	currentScene = scene;
}

void Engine::SceneManager::SaveScene()
{
	if (GetCurrentGameState() != Engine::GameState::Stopped)
	{
		Window::Console::Log("Save operation is only permitted when the game is not running.");
		return;
	}

	// Save level
	serialiseManager_.SaveLevel(currentScene);
	Window::Console::Log("Current Level Saved: " + currentScene);
	Window::Console::Log("Total Object Count: " + std::to_string(gameObjectManager_.GetAllActiveGameObjects().size()));
}

void Engine::SceneManager::LoadScene()
{
	// Reset active object data
	gameObjectManager_.ResetActiveObjects();

	// Load level
	serialiseManager_.LoadLevel(currentScene);
	Window::Console::Log("Loaded Level: " + currentScene);
	Window::Console::Log("Total Object Count: " + std::to_string(gameObjectManager_.GetAllActiveGameObjects().size()));
}

void Engine::SceneManager::SetGameState(GameState newGameState, bool triggerEvent)
{
	if (triggerEvent == true)
	{
		eventManager_.Trigger<EventType::OnGameStateChange>(static_cast<char>(newGameState));

		if (newGameState == GameState::Stopped)
		{
			LoadScene();
		}
	}

	currentGameState = newGameState;

	switch (currentGameState)
	{
		case GameState::Ready:
			Window::Console::Log("------ Game is Initialising ------");
			break;

		case GameState::Playing:
			Window::Console::Log("------ Game is Playing ------");
			break;

		case GameState::Paused:
			Window::Console::Log("------ Game is Paused ------");
			break;

		case GameState::Stopped:
			Window::Console::Log("------ Game has Stopped ------");
			break;

		case GameState::Loading:
			Window::Console::Log("------ Game is Loading ------");
			break;
	}
}