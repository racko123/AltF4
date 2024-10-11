/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_engine.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains implementations for Game Engine class.
\log		11/09/24 - Created file
			25/09/24 - Added GameEngine class definitions
*/
//========================================================================================//

//===================//
//	HEADERS
//===================//

#include "core_engine.hpp"

//===================//
//	DEFINITIONS
//===================//

Engine::GameEngine::GameEngine(size_t maxObjects)
	: maxObjects_(maxObjects),
	eventManager_(),
	componentManager_(maxObjects),
	gameObjectManager_(componentManager_, maxObjects),
	inputManager_(),
	serialiseManager_(gameObjectManager_),
	sceneManager_(gameObjectManager_, serialiseManager_),
	services_(gameObjectManager_, componentManager_, eventManager_, inputManager_),
	systemManager_(services_)
{

}

void Engine::GameEngine::Initialise()
{
	// Register Systems
	systemManager_.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager_.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");
	systemManager_.RegisterSystem<Engine::CollisionSystem>("CollisionSystem");
	systemManager_.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager_.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

	// Escape to close the game
	if (inputManager_.CheckKeyTriggered(GLFW_KEY_ESCAPE))
	{
		glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow, GLFW_TRUE);
	}

	ObjectPool<PhysicsComponent>& physicsPool = componentManager_.GetComponentPool<PhysicsComponent>();
	ObjectPool<TransformComponent>& transformPool = componentManager_.GetComponentPool<TransformComponent>();
	for (size_t index : physicsPool.GetAllActiveObjectIndexes())
	{
		if (gameObjectManager_.GetObjectName(index) != "Player")
		{
			continue;
		}
		PhysicsComponent& playerPhysics = physicsPool.GetObjectReference(index);
		TransformComponent& playerTransform = transformPool.GetObjectReference(index);

		playerPhysics.velocity.SetZero();
		float transformSpeed = 50.f;

		if (inputManager_.CheckKeyHeld(GLFW_KEY_W))
		{
			playerPhysics.velocity.y -= 100;
		}

		if (inputManager_.CheckKeyHeld(GLFW_KEY_S))
		{
			playerPhysics.velocity.y += 100;
		}

		if (inputManager_.CheckKeyHeld(GLFW_KEY_A))
		{
			playerPhysics.velocity.x -= 100;
		}

		if (inputManager_.CheckKeyHeld(GLFW_KEY_D))
		{
			playerPhysics.velocity.x += 100;
		}

		// scale Y value up
		if (inputManager_.CheckKeyHeld(GLFW_KEY_UP))
		{
			playerTransform.scale.y += transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value down
		if (inputManager_.CheckKeyHeld(GLFW_KEY_DOWN))
		{
			playerTransform.scale.y -= transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value up
		if (inputManager_.CheckKeyHeld(GLFW_KEY_RIGHT))
		{
			playerTransform.scale.x += transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// scale Y value down
		if (inputManager_.CheckKeyHeld(GLFW_KEY_LEFT))
		{
			playerTransform.scale.x -= transformSpeed * DELTA_TIME_EXPLICIT;
		}

		// updates the object's rotation (rotates clockwise)
		if (inputManager_.CheckKeyHeld(GLFW_KEY_R))
		{
			playerTransform.rotation -= transformSpeed * DELTA_TIME_EXPLICIT;
		}
	}

	// Update All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

void Engine::GameEngine::Terminate()
{
	// Terminate All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager_.Clear();
	componentManager_.Clear();
	gameObjectManager_.Clear();
	eventManager_.Clear();
	inputManager_.Clear();
}