/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

// variables
namespace
{
	size_t const MAX_OBJECT_COUNT = 1024;

	// Managers
	Engine::ComponentManager componentManager(MAX_OBJECT_COUNT);
	Engine::SystemManager systemManager(componentManager);
	Engine::GameObjectManager gameObjectManager(componentManager, MAX_OBJECT_COUNT);

	#pragma region System & Component Example
	class TestComponent : public Engine::Component
	{
		public:
			float x{ 0 }, y{ 0 };

			virtual std::string Serialize() 
			{
				std::ostringstream stream;
				stream << std::fixed << x << ' ';
				stream << std::fixed << y << ' ';
				return stream.str();
			}

			virtual void Deserialize(std::string const& data)
			{
				std::istringstream stream{ data };
				stream >> x;
				stream >> y;
			}
	};
	class TestSystem : public Engine::System
	{
		public:
			// cm refers to componentManager. Abbreviation is used since
			// componentManager is already defined within the anonymous scope
			// Use componentManager otherwise.
			TestSystem(Engine::ComponentManager& cm) 
				: Engine::System("TestSystem", cm) {}
			void Initialise() override 
			{
				// Register Test Component
				componentManager_.RegisterComponent<TestComponent>("TestComponent");
			}
			void Update() override
			{
				// Lambda implementation
				componentManager_.UpdateComponents<TestComponent>([](TestComponent& component)
					{
						component.x += 5;
						component.y -= 5;
					});

				// Static implementation
				// componentManager_.UpdateComponents<TestComponent>(UpdateTestComponent);
			}
			static void UpdateTestComponent(TestComponent& component)
			{
				component.x -= 5;
				component.y += 5;
			}
			void Terminate() override {}
	};
	#pragma endregion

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

	void DeserialiseGraphicsColor()
	{
		// Load Prefabs
		std::string prefabDirectory{ "Assets/Prefabs/" };
		std::string prefabName{ "TestGraphicsColorTgt" };
		std::string prefabFileExtension{ ".txt" };

		std::ifstream prefabFile{ prefabDirectory + prefabName + prefabFileExtension };

		if (prefabFile.is_open() == false)
		{
			THROW_ERROR("Failed to load TestObj prefab.");
		}

		std::string line;
		std::getline(prefabFile, line);
		std::string objectName = line;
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

		gameObjectManager.RegisterPrefab(objectName, prefab);

		prefabFile.close();
	}

	void DeserialiseColorLine()
	{
		// Load Prefabs
		std::string prefabDirectory{ "Assets/Prefabs/" };
		std::string prefabName{ "TestColorLine" };
		std::string prefabFileExtension{ ".txt" };

		std::ifstream prefabFile{ prefabDirectory + prefabName + prefabFileExtension };

		if (prefabFile.is_open() == false)
		{
			THROW_ERROR("Failed to load TestObj prefab.");
		}

		std::string line;
		std::getline(prefabFile, line);
		std::string objectName = line;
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

		gameObjectManager.RegisterPrefab(objectName, prefab);

		prefabFile.close();
	}
	void DeserialiseColorDot()
	{
		// Load Prefabs
		std::string prefabDirectory{ "Assets/Prefabs/" };
		std::string prefabName{ "TestColorDot" };
		std::string prefabFileExtension{ ".txt" };

		std::ifstream prefabFile{ prefabDirectory + prefabName + prefabFileExtension };

		if (prefabFile.is_open() == false)
		{
			THROW_ERROR("Failed to load TestObj prefab.");
		}

		std::string line;
		std::getline(prefabFile, line);
		std::string objectName = line;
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

		gameObjectManager.RegisterPrefab(objectName, prefab);

		prefabFile.close();
	}

	void TestLoadLevel()
	{
		// Load Levels
		std::string levelDirectory{ "Assets/Levels/" };
		std::string levelName{ "TestGraphicsColorTgt" };
		std::string levelFileExtension{ ".txt" };
		std::ifstream levelFile{ levelDirectory + levelName + levelFileExtension };

		if (levelFile.is_open() == false)
		{
			THROW_ERROR("Failed to load TestLevel level.");
		}

		std::string line;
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
	}

	#pragma endregion
}

Engine::GameObject parent;
Engine::GameObject child;

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<TestSystem>();
	systemManager.RegisterSystem<Engine::TransformSystem>();
	systemManager.RegisterSystem<Engine::GraphicsSystem>();


	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	parent = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<Engine::TransformComponent>(parent).position_ = Vector2D(100, 50);

	child = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<Engine::TransformComponent>(child).position_ = Vector2D(10, -10);
	Engine::FollowParent(parent, gameObjectManager.GetComponent<Engine::TransformComponent>(child), Vector2D(50, 50));

	// Load Level
	//DeserialiseExample();
	DeserialiseColorLine();
	DeserialiseColorDot();
	DeserialiseGraphicsColor();
	TestLoadLevel();

	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
}

static void UpdateGameLoop()
{

	//std::cout << gameObjectManager.GetComponent<Engine::TransformComponent>(child).position_.ToString() << std::endl;

	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

static void ExitGameLoop()
{
	// Save Level
	//SerialiseExample();

	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
}