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
	// Save level
	serialiseManager_.SaveLevel(currentScene);
	Window::Console::Log("Current Level Saved: " + currentScene);
	Window::Console::Log("Total Object Count: " + std::to_string(gameObjectManager_.GetAllActiveGameObjects().size()));
}

void Engine::SceneManager::LoadScene()
{
	// Reset data
	gameObjectManager_.Reset();

	// Load all prefabs
	serialiseManager_.LoadAllPrefabs();

	// Load level
	serialiseManager_.LoadLevel(currentScene);
	// Window::Console::Log("Loaded Level: " + currentScene);
	// Window::Console::Log("Total Object Count: " + std::to_string(gameObjectManager_.GetAllActiveGameObjects().size()));
}

void Engine::SceneManager::LoadStressTestLevel()
{
	// Reset data
	gameObjectManager_.Reset();

	// Load all prefabs
	serialiseManager_.LoadAllPrefabs();

	// Randomiser
	std::random_device rd;
	std::default_random_engine dre(rd());
	std::uniform_real_distribution<float> distH(0, static_cast<float>(Window::GLFWApplication::windowHeight));
	std::uniform_real_distribution<float> distW(0, static_cast<float>(Window::GLFWApplication::windowWidth));
	std::uniform_real_distribution<float> vel(-5.0f, 5.0f);

	// 2500 objects with randomised values
	for (size_t x{}; x < 2500; ++x)
	{
		GameObject id = gameObjectManager_.CreatePrefabInstance("DefaultPrefab");
		gameObjectManager_.GetObjectData(id).lockTransform = false;
		gameObjectManager_.GetComponent<TransformComponent>(id).position.Set(distW(dre), distH(dre));
		gameObjectManager_.GetComponent<PhysicsComponent>(id).velocity.Set(vel(dre), vel(dre));
	}

	Window::Console::Log("Loaded Level: Custom Level with 2500 objects");
	Window::Console::Log("Total Object Count: " + std::to_string(gameObjectManager_.GetAllActiveGameObjects().size()));
}

void Engine::SceneManager::SetGameState(GameState newGameState, bool triggerEvent)
{
	if (triggerEvent == true)
	{
		eventManager_.Trigger<EventType::OnGameStateChange>(static_cast<char>(newGameState));
	}

	if (newGameState == GameState::Stopped)
	{
		LoadScene();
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
	}
}