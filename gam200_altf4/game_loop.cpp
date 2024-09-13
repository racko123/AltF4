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
			float x{ 0 }, y{ 0 };
	};

	class TestSystem : public Engine::System
	{
		public:
			TestSystem() : Engine::System("TestSystem") {}
			void Initialise() override {}
			void Update() override 
			{ 
				ObjectPool<TestComponent>& pool = componentManager.GetComponentPool<TestComponent>();
				for (size_t index : pool.GetAllActiveObjectIndexes())
				{
					pool.GetObjectReference(index).x -= 0.1f;
					pool.GetObjectReference(index).y += 0.1f;
				}
				
			}
			void Terminate() override {}
			void ReceiveSystemMessage(std::string const& message) override 
			{ 
				if (message == "update")
				{
					Update();
				}
			}
	};	
}

static void StartGameLoop()
{
	systemManager.RegisterSystem<TestSystem>();
	componentManager.RegisterComponent<TestComponent>();
	
	Engine::GameObject prefab = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<TestComponent>(prefab);
	gameObjectManager.GetComponent<TestComponent>(prefab).x = 5.0f;
	gameObjectManager.GetComponent<TestComponent>(prefab).y = 5.0f;
	gameObjectManager.MarkGameObjectAsPrefab(prefab);

	Engine::GameObject gameObj1 = gameObjectManager.CreateInstance(prefab);
	gameObjectManager.GetComponent<TestComponent>(gameObj1).x = 20.0f;

	Engine::GameObject gameObj2 = gameObjectManager.CreateInstance(prefab);
	gameObjectManager.GetComponent<TestComponent>(gameObj2).y = 10.0f;
	
	systemManager.InitialiseSystems();
}

static void UpdateGameLoop()
{
	systemManager.SendSystemMessage("TestSystem", "update");
}

static void ExitGameLoop()
{
	for (Engine::GameObject gameObject : gameObjectManager.GetAllActiveGameObjects())
	{
		std::cout << std::fixed << std::setprecision(2) <<
			gameObjectManager.GetComponent<TestComponent>(gameObject).x << ", " <<
			gameObjectManager.GetComponent<TestComponent>(gameObject).y << std::endl;
	}
	
	systemManager.TerminateSystems();
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
}