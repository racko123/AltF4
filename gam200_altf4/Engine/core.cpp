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

	// Load all prefabs
	serialiseManager.LoadAllPrefabs();

	// Load level
	serialiseManager.LoadLevel("SampleLevel");
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

	try {
		if (inputManager.CheckKeyTriggered(GLFW_KEY_P)) {
			throw std::runtime_error("Testing Error Exception");
		}
	}
	catch (std::exception const& exception)
	{
		Window::Console console;
		console.HandleException(exception);
		glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow, GLFW_TRUE);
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
		eventManager.Trigger<Engine::EventType::PlayerMove>(GLFW_KEY_W);
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_S))
	{
		eventManager.Trigger<Engine::EventType::PlayerMove>(GLFW_KEY_S);
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_A))
	{
		eventManager.Trigger<Engine::EventType::PlayerMove>(GLFW_KEY_A);
	}
	if (inputManager.CheckKeyHeld(GLFW_KEY_D))
	{
		eventManager.Trigger<Engine::EventType::PlayerMove>(GLFW_KEY_D);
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
