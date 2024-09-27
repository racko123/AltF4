////////////////////////////////////////////////////////////////////////////////////////////
// DEPRECATED                                                                             //
// A PLACEHOLDER IMPLEMENTATION FOR SERIALISATION                                         //
////////////////////////////////////////////////////////////////////////////////////////////

#include "Engine/core.hpp"

using namespace Engine;

static void SerialiseExample(GameObjectManager& gameObjectManager, ComponentManager& componentManager)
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

static void DeserialiseExample(GameObjectManager& gameObjectManager, ComponentManager& componentManager)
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

static void DeserialiseGraphicsColor(GameObjectManager& gameObjectManager, ComponentManager& componentManager)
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

static void DeserialiseColorLine(GameObjectManager& gameObjectManager, ComponentManager& componentManager)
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

static void DeserialiseColorDot(GameObjectManager& gameObjectManager, ComponentManager& componentManager)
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

static void TestLoadLevel(GameObjectManager& gameObjectManager, ComponentManager& componentManager)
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