/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

// variables
namespace
{
	size_t const MAX_OBJECT_COUNT = 1024;

	// MAIN DRIVERS
	Engine::ComponentManager componentManager(MAX_OBJECT_COUNT);
	Engine::SystemManager systemManager(componentManager);
	Engine::GameObjectManager gameObjectManager(componentManager, MAX_OBJECT_COUNT);

	// COMPONENT EXAMPLE
	class TestComponent : public Engine::Component
	{
		public:
			float x{ 0 }, y{ 0 };
	};

	// SYSTEM EXAMPLE
	class TestSystem : public Engine::System
	{
		public:
			// cm refers to componentManager. Abbreviation is used since
			// componentManager is already defined within the anonymous scope
			// Use componentManager otherwise.
			TestSystem(Engine::ComponentManager& cm) 
				: Engine::System("TestSystem", cm) {}
			void Initialise() override {}
			void Update() override
			{
				// Lambda implementation
				componentManager_.UpdateComponents<TestComponent>([](TestComponent& component)
					{
						component.x += 5;
						component.y -= 5;
					});

				// Static implementation
				componentManager_.UpdateComponents<TestComponent>(UpdateTestComponent);
			}
			static void UpdateTestComponent(TestComponent& component)
			{
				component.x -= 5;
				component.y += 5;
			}
			void Terminate() override {}
	};	
}

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<TestSystem>();
	systemManager.RegisterSystem<Graphics::GraphicsSystem>();

	// Register Components Sequentially
	componentManager.RegisterComponent<TestComponent>();
	componentManager.RegisterComponent<Component::TextureComponent>();
	
	// Create a Prefab
	Engine::GameObject prefab = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<TestComponent>(prefab);
	gameObjectManager.GetComponent<TestComponent>(prefab).x = 10.0f;
	gameObjectManager.GetComponent<TestComponent>(prefab).y = 10.0f;
	gameObjectManager.AddComponent<Component::TextureComponent>(prefab);
	gameObjectManager.GetComponent<Component::TextureComponent>(prefab).init("shader_texture");
	gameObjectManager.MarkGameObjectAsPrefab(prefab);

	// Instancing Game Objects
	for (size_t x = 0; x < 1; ++x)
	{
		Engine::GameObject instance = gameObjectManager.CreateInstance(prefab);
		gameObjectManager.GetComponent<TestComponent>(instance).x *= x;
		gameObjectManager.GetComponent<TestComponent>(instance).y *= x;
	}

	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);
	
	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
}

static void UpdateGameLoop()
{
	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

static void ExitGameLoop()
{
	// Access Active Game Objects
	for (Engine::GameObject gameObject : gameObjectManager.GetAllActiveGameObjects())
	{
		std::cout << std::fixed << std::setprecision(2) <<
			gameObjectManager.GetComponent<TestComponent>(gameObject).x << ", " <<
			gameObjectManager.GetComponent<TestComponent>(gameObject).y << std::endl;
	}
	
	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
}