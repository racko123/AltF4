/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

//test
#include "Engine/Systems/Physics/physics_system.hpp"

// variables
namespace
{
	// Managers
	size_t const MAX_OBJECT_COUNT = 1024;
	Engine::EventManager eventManager;
	Engine::ComponentManager componentManager(MAX_OBJECT_COUNT);
	Engine::GameObjectManager gameObjectManager(componentManager, MAX_OBJECT_COUNT);
	Engine::SystemService services(gameObjectManager, componentManager, eventManager);
	Engine::SystemManager systemManager(services);

	#pragma region Serialisation Example
	void SerialiseExample()
	{
		// Save Levels
		std::string levelDirectory{ "Assets/Levels/" };
		std::string levelName{ "TestLevelOutput" };
		std::string levelFileExtension{ ".txt" };
		std::fstream levelFile{ levelDirectory + levelName + levelFileExtension };

		std::cout << "Saving Level..." << std::endl;

		for (Engine::GameObject gameObject : gameObjectManager.GetAllActiveGameObjects())
		{
			std::cout << "===================================" << std::endl;
			std::cout << "Object: " << gameObjectManager.GetObjectName(gameObject) << std::endl;
			levelFile << gameObjectManager.GetObjectName(gameObject) << std::endl;

			for (std::string const& componentName : componentManager.GetComponentTypeNames())
			{
				std::string componentData;
				if (componentManager.SerialiseComponent(gameObject, componentName, componentData) == true)
				{
					levelFile << componentName << std::endl;
					std::cout << "Component: " << componentName << std::endl;
					levelFile << componentData << std::endl;
					std::cout << "Data: " << componentData << std::endl;
				}
			}
		}

		std::cout << "===================================" << std::endl;
		std::cout << "Level Saved" << std::endl;

		levelFile.close();
	}
	void DeserialiseExample()
	{
		// Load Prefabs
		std::string prefabDirectory{ "Assets/Prefabs/" };
		std::string prefabName{ "TestObj" };
		std::string prefabFileExtension{ ".txt" };

		std::ifstream prefabFile{ prefabDirectory + prefabName + prefabFileExtension };

		if (prefabFile.is_open() == false)
		{
			THROW_ERROR("Failed to load TestObj prefab.");
		}

		std::string line;
		Engine::GameObject prefab = gameObjectManager.CreateGameObject();
		while (std::getline(prefabFile, line))
		{
			if (componentManager.IsComponentRegistered(line) == true)
			{
				std::string componentName{ line };
				std::getline(prefabFile, line);
				componentManager.DeserialiseComponent(prefab, componentName, line);
			}
		}

		gameObjectManager.RegisterPrefab(prefabName, prefab);

		prefabFile.close();

		// Load Levels
		std::string levelDirectory{ "Assets/Levels/" };
		std::string levelName{ "TestLevel" };
		std::string levelFileExtension{ ".txt" };
		std::ifstream levelFile{ levelDirectory + levelName + levelFileExtension };

		if (levelFile.is_open() == false)
		{
			THROW_ERROR("Failed to load TestLevel level.");
		}

		Engine::GameObject objectRef{};
		while (std::getline(levelFile, line))
		{
			if (gameObjectManager.IsPrefabRegistered(line) == true)
			{
				objectRef = gameObjectManager.CreateInstanceByName(line);
			}

			if (componentManager.IsComponentRegistered(line) == true)
			{
				std::string componentName{ line };
				std::getline(levelFile, line);
				componentManager.DeserialiseComponent(objectRef, componentName, line);
			}
		}

		levelFile.close();
	}
	#pragma endregion
}

Engine::GameObject parent;
Engine::GameObject child;

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	
	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	// Test Implementation
	Engine::EventCallbackIdentifier id = eventManager.RegisterCallback([](Engine::EventContext const& context)
		{
			switch (context.GetEventType())
			{
				case Engine::EventType::OnKeyDown:
				{
					auto val = context.GetContext<Engine::EventType::OnKeyDown>();
					std::cout << typeid(val).name() << std::endl;
					std::cout << val << std::endl;
					break;
				}
				case Engine::EventType::UserDefined:
				{	
					auto val = context.GetContext<Engine::EventType::UserDefined>();
					std::cout << typeid(val).name() << std::endl;
					std::cout << val << std::endl;
					break;
				}
			}
		});

	eventManager.Subscribe<Engine::EventType::OnKeyDown>(id);
	eventManager.Subscribe<Engine::EventType::UserDefined>(id);

	eventManager.Trigger<Engine::EventType::OnKeyDown>(69);
	eventManager.Trigger<Engine::EventType::UserDefined>("Hello World");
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