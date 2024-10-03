/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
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
