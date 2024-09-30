/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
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
	systemManager(services)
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

	// Create Prefab
	GameObject prefab = gameObjectManager.CreateGameObject();
	
	TransformComponent& transform = gameObjectManager.AddComponent<TransformComponent>(prefab);
	transform.scale_.Set(100, 100);
	transform.rotation_ = 0;
	
	PhysicsComponent& physics = gameObjectManager.AddComponent<PhysicsComponent>(prefab);
	physics.isUsingExternalForces_ = false;
	
	//CollisionComponent& collision = gameObjectManager.AddComponent<CollisionComponent>(prefab);
	//collision.CreateCollider(CollisionType::Rectangle);
	
	TextureComponent& texture = gameObjectManager.AddComponent<TextureComponent>(prefab);
	texture.Deserialize("Arrow_Down");
	
	gameObjectManager.RegisterPrefab("Default", prefab);
	
	

	// Randomiser
	std::random_device randomDevice;
	std::default_random_engine defaultRandomEngine(randomDevice());
	auto randomise = [&defaultRandomEngine](float min = -1, float max = 1) -> float
		{
			std::uniform_real_distribution<float> distribution(min, max);
			return distribution(defaultRandomEngine);
		};
	
	// Create Instances
	for (size_t x = 0; x < 2; ++x)
	{
		GameObject instance = gameObjectManager.CreateInstance(prefab);
		gameObjectManager.GetComponent<TransformComponent>(instance).position_.Set(randomise(0, 800), randomise(0, 600));
		gameObjectManager.GetComponent<PhysicsComponent>(instance).velocity_.Set(randomise(-10, 10), randomise(-10, 10));
	}
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager.ProcessInput(Window::GLFWApplication::ptrWindow_); // must be first

	// Escape to close the game
	if (inputManager.CheckKeyTriggered(GLFW_KEY_W))
	{
		glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow_, GLFW_TRUE);
	}

	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

void Engine::GameEngine::Terminate()
{
	serialisemanager.Serialise(gameObjectManager);
	serialisemanager.Deserialise(gameObjectManager, "Assets/Levels/text.json");
	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
	eventManager.Clear();
	inputManager.Clear();
}
