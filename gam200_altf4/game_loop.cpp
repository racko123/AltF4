/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

// variables
namespace
{
	// Managers
	size_t const MAX_SIZE = 10000;
	size_t const MAX_INSTANCES = 200;

	Engine::EventManager eventManager;
	Engine::ComponentManager componentManager(MAX_SIZE);
	Engine::GameObjectManager gameObjectManager(componentManager, MAX_SIZE);
	Engine::InputManager inputManager;

	Engine::SystemServices services(gameObjectManager, componentManager, eventManager, inputManager);
	Engine::SystemManager systemManager(services);
}

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<TransformSystem>("TransformSystem");
	systemManager.RegisterSystem<PhysicsSystem>("PhysicsSystem");
	systemManager.RegisterSystem<CollisionSystem>("CollisionSystem");
	systemManager.RegisterSystem<GraphicsSystem>("GraphicsSystem");
	
	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);
	
	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
	
	// Create Prefab
	GameObject prefab = gameObjectManager.CreateGameObject();
	
	TransformComponent& transform = gameObjectManager.AddComponent<TransformComponent>(prefab);
	transform.scale_.Set(10, 10);
	transform.rotation_ = 0;
	
	PhysicsComponent& physics = gameObjectManager.AddComponent<PhysicsComponent>(prefab);
	physics.isUsingExternalForces_ = false;
	
	CollisionComponent& collision = gameObjectManager.AddComponent<CollisionComponent>(prefab);
	collision.CreateCollider(CollisionType::Rectangle);
	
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
	for (size_t x = 0; x < MAX_INSTANCES; ++x)
	{
		GameObject instance = gameObjectManager.CreateInstance(prefab);
		gameObjectManager.GetComponent<TransformComponent>(instance).position_.Set(randomise(0, 800), randomise(0, 600));
		gameObjectManager.GetComponent<PhysicsComponent>(instance).velocity_.Set(randomise(-10, 10), randomise(-10, 10));
	}
}

static void UpdateGameLoop()
{
	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

static void ExitGameLoop()
{
	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);
	
	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
	eventManager.Clear();
}