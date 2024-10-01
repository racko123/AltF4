/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core.cpp
\author
\brief
\log
*/
//========================================================================================//

//===================//
//	HEADERS
//===================//

#include "core.hpp"


//===================//
//	DEFINITIONS
//===================//

Engine::GameEngine::GameEngine(size_t maxObjects)
	: maxObjects_(maxObjects),
	eventManager(),
	componentManager(maxObjects),
	gameObjectManager(componentManager, maxObjects),
	inputManager(),
	services(gameObjectManager, componentManager, eventManager, inputManager),
	systemManager(services),
	serialiseManager(gameObjectManager)
{

}

void Engine::GameEngine::Initialise()
{
	// Register Systems
	systemManager.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");
	systemManager.RegisterSystem<Engine::CollisionSystem>("CollisionSystem");
	systemManager.RegisterSystem<Engine::PlayerSystem>("PlayerSystem");
	systemManager.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	// temp
	// Create Player
	GameObject playerObject = gameObjectManager.CreateGameObject();

	TransformComponent& playerTransform = gameObjectManager.AddComponent<TransformComponent>(playerObject);
	playerTransform.scale_.Set(100, 100);
	playerTransform.position_.Set(100, 100);
	playerTransform.rotation_ = 0;

	PhysicsComponent& playerPhysics = gameObjectManager.AddComponent<PhysicsComponent>(playerObject);
	playerPhysics.isUsingExternalForces_ = false;

	PlayerComponent& player = gameObjectManager.AddComponent<PlayerComponent>(playerObject);
	player.isAlive = true;

	TextureComponent& playerTexture = gameObjectManager.AddComponent<TextureComponent>(playerObject);
	playerTexture.Deserialize("Stickman");

	// Load all prefabs
	serialiseManager.LoadAllPrefabs();

	// Load level
	serialiseManager.LoadLevel("SampleLevel");
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

	// Escape to close the game
	if (inputManager.CheckKeyTriggered(GLFW_KEY_ESCAPE))
	{
		glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow, GLFW_TRUE);
	}

	if (inputManager.CheckKeyTriggered(GLFW_KEY_Q))
	{
		eventManager.Trigger<Engine::EventType::SetDebugDraw>(NULL);
	}

	// player movement
	// held isnt working
	if (inputManager.CheckKeyTriggered(GLFW_KEY_W))
	{
		eventManager.Trigger<Engine::EventType::UserDefined>("PlayerUp");
	}
	if (inputManager.CheckKeyTriggered(GLFW_KEY_S))
	{
		eventManager.Trigger<Engine::EventType::UserDefined>("PlayerDown");
	}
	if (inputManager.CheckKeyTriggered(GLFW_KEY_A))
	{
		eventManager.Trigger<Engine::EventType::UserDefined>("PlayerLeft");
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_D))
	{
		eventManager.Trigger<Engine::EventType::UserDefined>("PlayerRight");
	}

	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

void Engine::GameEngine::Terminate()
{
	// Save level
	serialiseManager.SaveLevel("SampleLevel-Saved");

	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
	eventManager.Clear();
	inputManager.Clear();
}
