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
			void Update() override {}
			void Terminate() override {}
	};	
}

static void StartGameLoop()
{
	systemManager.RegisterSystem<TestSystem>();
	componentManager.RegisterComponent<TestComponent>();
	
	Engine::GameObject prefab = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<TestComponent>(prefab);
	gameObjectManager.GetComponent<TestComponent>(prefab).x = 10.0f;
	gameObjectManager.GetComponent<TestComponent>(prefab).y = 10.0f;
	gameObjectManager.MarkGameObjectAsPrefab(prefab);

	Engine::GameObject gameObj1 = gameObjectManager.CreateInstance(prefab);

	Engine::GameObject gameObj2 = gameObjectManager.CreateInstance(prefab);
	gameObjectManager.GetComponent<TestComponent>(gameObj2).y = 30.0f;
	
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
}

static void UpdateGameLoop()
{
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

static void ExitGameLoop()
{
	for (Engine::GameObject gameObject : gameObjectManager.GetAllActiveGameObjects())
	{
		std::cout << std::fixed << std::setprecision(2) <<
			gameObjectManager.GetComponent<TestComponent>(gameObject).x << ", " <<
			gameObjectManager.GetComponent<TestComponent>(gameObject).y << std::endl;
	}
	
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
}