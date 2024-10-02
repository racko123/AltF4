/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core.cpp
\author		Jing Ting (a.jingting@digipen.edu)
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

	// Load all prefabs
	serialiseManager.LoadAllPrefabs();

	// Load level
	serialiseManager.LoadLevel("SampleLevel");

	for (size_t go : gameObjectManager.GetAllActiveGameObjects())
	{
		gameObjectManager.AddComponent<CollisionComponent>(go).CreateCollider(CollisionType::Rectangle);
		if (gameObjectManager.IsComponentActive<PhysicsComponent>(go) == false) gameObjectManager.AddComponent<PhysicsComponent>(go);
	}
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

	// Test code to throw and exception and log to error_report.txt

	if (inputManager.CheckKeyTriggered(GLFW_KEY_P)) {
		throw std::runtime_error("Testing Error Exception");
	}

	// Escape to close the game
	if (inputManager.CheckKeyTriggered(GLFW_KEY_ESCAPE))
	{
		glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow, GLFW_TRUE);
	}

	if (inputManager.CheckKeyTriggered(GLFW_KEY_Q))
	{
		eventManager.Trigger<Engine::EventType::SetDebugDraw>(NULL);
	}

	// Player movement
	if (inputManager.CheckKeyHeld(GLFW_KEY_W))
	{
		eventManager.Trigger<Engine::EventType::PlayerUp>(NULL);
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_S))
	{
		eventManager.Trigger<Engine::EventType::PlayerDown>(NULL);
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_A))
	{
		eventManager.Trigger<Engine::EventType::PlayerLeft>(NULL);
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_D))
	{
		eventManager.Trigger<Engine::EventType::PlayerRight>(NULL);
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
