/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

// variables
namespace
{
	using namespace Engine;

	// Managers
	EventManager eventManager;
	ComponentManager componentManager;
	GameObjectManager gameObjectManager(componentManager);

	SystemServices services(gameObjectManager, componentManager, eventManager);
	SystemManager systemManager(services);
}

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<TransformSystem>("TransformSystem");
	systemManager.RegisterSystem<PhysicsSystem>("PhysicsSystem");
	systemManager.RegisterSystem<CollisionSystem>("CollisionSystem");

	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	// Create Prefab
	GameObject prefab = gameObjectManager.CreateGameObject();

	TransformComponent& transform = gameObjectManager.AddComponent<TransformComponent>(prefab);
	transform.scale_.Set(5, 5);
	transform.rotation_ = 0;

	PhysicsComponent& physics = gameObjectManager.AddComponent<PhysicsComponent>(prefab);
	physics.isUsingExternalForces_ = false;

	CollisionComponent& collision = gameObjectManager.AddComponent<CollisionComponent>(prefab);
	collision.CreateCollider(CollisionType::Rectangle);

	gameObjectManager.RegisterPrefab("Default", prefab);

	// Randomiser
	std::random_device randomDevice;
	std::default_random_engine defaultRandomEngine(randomDevice());
	auto randomise = [&defaultRandomEngine](float min = 0, float max = 1) -> float 
		{ 
			std::uniform_real_distribution<float> distribution(min, max);
			return distribution(defaultRandomEngine); 
		};

	// Create Instances
	for (size_t x = 0; x < 5; ++x)
	{
		GameObject instance = gameObjectManager.CreateInstance(prefab);
		gameObjectManager.GetComponent<TransformComponent>(instance).position_.Set(randomise(), randomise());
	}
}

static void UpdateGameLoop()
{
	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

static void ExitGameLoop()
{
	// Debug Instances
	for (size_t index : gameObjectManager.GetAllActiveGameObjects())
	{
		std::cout << "================================" << std::endl;
		std::cout << "Debugging Data stored at index " << index << std::endl;
		std::cout << "Position: " << gameObjectManager.GetComponent<TransformComponent>(index).position_ << std::endl;
		std::cout << "Velocity: " << gameObjectManager.GetComponent<PhysicsComponent>(index).velocity_ << std::endl;
		std::cout << "IsTriggered: " << gameObjectManager.GetComponent<CollisionComponent>(index).IsTriggered() << std::endl;
	}
	std::cout << "================================" << std::endl;

	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
	eventManager.Clear();
}