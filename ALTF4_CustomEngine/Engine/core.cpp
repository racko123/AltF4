/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains implementations for Game Engine class.
\log		11/09/24 - Created file
			25/09/24 - Added GameEngine class definitions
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
	systemManager.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	// Load default level
	LoadLevel("SampleLevel");
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

	if (inputManager.CheckKeyTriggered(GLFW_KEY_1)) 
	{
		LoadLevel("SampleLevel");
	}

	if (inputManager.CheckKeyTriggered(GLFW_KEY_2))
	{
		LoadStressTestLevel();
	}

	if (inputManager.CheckKeyTriggered(GLFW_KEY_3))
	{
		SaveLevel("SampleLevel-Saved");
	}

	if (inputManager.CheckKeyTriggered(GLFW_KEY_4))
	{
		LoadLevel("SampleLevel-Saved");
	}

	// Test code to throw and exception and log to error_report.txt
	if (inputManager.CheckKeyTriggered(GLFW_KEY_P)) 
	{
		THROW_ERROR("Testing Error Exception");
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

	ObjectPool<PhysicsComponent>& physicsPool = componentManager.GetComponentPool<PhysicsComponent>();
	ObjectPool<TransformComponent>& transformPool = componentManager.GetComponentPool<TransformComponent>();
	for (size_t index : physicsPool.GetAllActiveObjectIndexes())
	{
		if (gameObjectManager.GetObjectName(index) != "Player")
		{
			continue;
		}
		PhysicsComponent& playerPhysics = physicsPool.GetObjectReference(index);
		TransformComponent& playerTransform = transformPool.GetObjectReference(index);

		playerPhysics.velocity.SetZero();
		float transformSpeed = 50.f;

		if (inputManager.CheckKeyHeld(GLFW_KEY_W))
		{
			playerPhysics.velocity.y -= 100;
		}

		if (inputManager.CheckKeyHeld(GLFW_KEY_S))
		{
			playerPhysics.velocity.y += 100;
		}

		if (inputManager.CheckKeyHeld(GLFW_KEY_A))
		{
			playerPhysics.velocity.x -= 100;
		}

		if (inputManager.CheckKeyHeld(GLFW_KEY_D))
		{
			playerPhysics.velocity.x += 100;
		}

		// scale Y value up
		if (inputManager.CheckKeyHeld(GLFW_KEY_UP))
		{
			playerTransform.scale.y += transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value down
		if (inputManager.CheckKeyHeld(GLFW_KEY_DOWN))
		{
			playerTransform.scale.y -= transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value up
		if (inputManager.CheckKeyHeld(GLFW_KEY_RIGHT))
		{
			playerTransform.scale.x += transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value down
		if (inputManager.CheckKeyHeld(GLFW_KEY_LEFT))
		{
			playerTransform.scale.x -= transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// updates the object's rotation (rotates clockwise)
		if (inputManager.CheckKeyHeld(GLFW_KEY_R))
		{
			playerTransform.rotation -= transformSpeed * DELTA_TIME_EXPLICIT;
		}
	}

	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

void Engine::GameEngine::Terminate()
{
	// Save Level
	SaveLevel("SampleLevel-Saved");

	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
	eventManager.Clear();
	inputManager.Clear();
}

void Engine::GameEngine::SaveLevel(std::string levelName)
{
	// Save level
	serialiseManager.SaveLevel(levelName);
	std::cout << "Current Level Saved: " << levelName << std::endl;
	std::cout << "Total Object Count: " << gameObjectManager.GetAllActiveGameObjects().size() << std::endl;
}

void Engine::GameEngine::LoadLevel(std::string levelName)
{
	// Reset data
	componentManager.Reset();
	gameObjectManager.Reset();

	// Load all prefabs
	serialiseManager.LoadAllPrefabs();

	// Load level
	serialiseManager.LoadLevel(levelName);
	std::cout << "Loaded Level: " << levelName << std::endl;
	std::cout << "Total Object Count: " << gameObjectManager.GetAllActiveGameObjects().size() << std::endl;
}

void Engine::GameEngine::LoadStressTestLevel()
{
	// Reset data
	componentManager.Reset();
	gameObjectManager.Reset();

	// Load all prefabs
	serialiseManager.LoadAllPrefabs();

	// Randomiser
	std::random_device rd;
	std::default_random_engine dre(rd());
	std::uniform_real_distribution<float> distH(0, static_cast<float>(Window::GLFWApplication::windowHeight));
	std::uniform_real_distribution<float> distW(0, static_cast<float>(Window::GLFWApplication::windowWidth));

	// 2500 objects with randomised values
	for (size_t x{}; x < 2500; ++x)
	{
		GameObject id = gameObjectManager.CreateInstanceByName("StressTest-Object");
		gameObjectManager.GetComponent<TransformComponent>(id).position.Set(distW(dre), distH(dre));
	}

	std::cout << "Loaded Level: Custom Level with 2500 objects" << std::endl;
	std::cout << "Total Object Count: " << gameObjectManager.GetAllActiveGameObjects().size() << std::endl;
}