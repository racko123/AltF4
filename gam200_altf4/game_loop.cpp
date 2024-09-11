/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

// variables
namespace
{
	size_t const MAX_OBJECT_COUNT = 1024;

	Engine::SystemManager systemManager;
	Engine::ComponentManager componentManager(MAX_OBJECT_COUNT);
	Engine::GameObjectManager gameObjectManager(componentManager, MAX_OBJECT_COUNT);

	class TestComponent : public Engine::Component
	{
		public:
			float x, y;
	};

	class TestSystem : public Engine::System
	{
		public:
			void initialise() override {}
			void update() override 
			{ 
				ObjectPool<TestComponent>& pool = componentManager.getComponentPool<TestComponent>();
				for (size_t index : pool.getAllActiveObjects())
				{
					pool.getObject(index).x -= 0.1f;
					pool.getObject(index).y += 0.1f;
				}
				
			}
			void terminate() override {}
			void receiveMessage(std::string const& message) override { UNREFERENCED_PARAMETER(message); }
	};	
}

static void StartGameLoop()
{
	systemManager.registerSystem<TestSystem>();
	componentManager.registerComponent<TestComponent>();
	
	Engine::GameObject prefab = gameObjectManager.createGameObject();
	gameObjectManager.addComponent<TestComponent>(prefab);
	gameObjectManager.getComponent<TestComponent>(prefab).x = 5.0f;
	gameObjectManager.getComponent<TestComponent>(prefab).y = 5.0f;
	gameObjectManager.markGameObjectAsPrefab(prefab);

	Engine::GameObject gameObj1 = gameObjectManager.createInstance(prefab);
	gameObjectManager.getComponent<TestComponent>(gameObj1).x = 20.0f;

	Engine::GameObject gameObj2 = gameObjectManager.createInstance(prefab);
	gameObjectManager.getComponent<TestComponent>(gameObj2).y = 10.0f;
	
	systemManager.initialiseSystems();
}

static void UpdateGameLoop()
{
	systemManager.updateSystems();
}

static void ExitGameLoop()
{
	for (Engine::GameObject gameObject : gameObjectManager.getAllActiveGameObjects())
	{
		std::cout << std::fixed << std::setprecision(2) <<
			gameObjectManager.getComponent<TestComponent>(gameObject).x << ", " <<
			gameObjectManager.getComponent<TestComponent>(gameObject).y << std::endl;
	}
	
	systemManager.terminateSystems();
	systemManager.clear();
	componentManager.clear();
	gameObjectManager.clear();
}