/*========================================================================================//
//                         TEMPORARY FILE FOR DEBUGGING PURPOSES                          //
//========================================================================================*/

// includes
#include "Engine/core.hpp"

//test
#include "Engine/Systems/Physics/physics_system.hpp"
#include "Engine/Systems/Collision/collision_system.hpp"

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
	#pragma endregion
}

Engine::GameObject parent;
Engine::GameObject child;

// collision variables obj A and B to test
Engine::GameObject testObjectA_ = gameObjectManager.CreateGameObject();
Engine::GameObject testObjectB_ = gameObjectManager.CreateGameObject();

void TestCollision()
{
	auto& transformA = gameObjectManager.AddComponent<Engine::TransformComponent>(testObjectA_);
	auto& collisionA = gameObjectManager.AddComponent<Engine::CollisionComponent>(testObjectA_);
	auto& physicsA   = gameObjectManager.AddComponent<Engine::PhysicsComponent>(testObjectA_);

	auto& transformB = gameObjectManager.AddComponent<Engine::TransformComponent>(testObjectB_);
	auto& collisionB = gameObjectManager.AddComponent<Engine::CollisionComponent>(testObjectB_);
	auto& physicsB   = gameObjectManager.AddComponent<Engine::PhysicsComponent>(testObjectB_);

	// initial positions and sizes of objects
	transformA.position_ = Vector2D(0, 0);
	collisionA.SetSize(Vector2D(10, 10));
	physicsA.velocity_ = Vector2D(1, 0);

	transformB.position_ = Vector2D(20, 0);
	collisionB.SetSize(Vector2D(10, 10));
	physicsB.velocity_ = Vector2D(-1, 0);

	std::cout << "Collision testings:" << std::endl;
}

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<TestSystem>();
	systemManager.RegisterSystem<Engine::PhysicsSystem>();
	systemManager.RegisterSystem<Engine::TransformSystem>();
	systemManager.RegisterSystem<Graphics::GraphicsSystem>();
	systemManager.RegisterSystem<Engine::CollisionSystem>();

	// Initialise All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	// Load Level
	DeserialiseExample();

	// Test physics
	parent = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<Engine::TransformComponent>(parent).position_ = Vector2D(100, 50);
	Engine::PhysicsComponent& phys = gameObjectManager.AddComponent<Engine::PhysicsComponent>(parent);

	phys.isUsingExternalForces_ = true;
	Vector2D force(100, 0);
	Engine::ApplyForce(phys, force);
	std::cout << "Applied force of " << force << std::endl;

	child = gameObjectManager.CreateGameObject();
	gameObjectManager.AddComponent<Engine::TransformComponent>(child).position_ = Vector2D(10, -10);
	Engine::FollowParent(parent, gameObjectManager.GetComponent<Engine::TransformComponent>(child), Vector2D(50, 50));

	// test collision
	TestCollision();

}

static void UpdateGameLoop()
{
	static size_t frameToPrint = 0;
	++frameToPrint;
	if (frameToPrint > 100 && gameObjectManager.GetComponent<Engine::PhysicsComponent>(parent).velocity_.IsZero() == false)
	{
		std::cout << "Vel: " << gameObjectManager.GetComponent<Engine::PhysicsComponent>(parent).velocity_ << " | "
		<< "Pos: " << gameObjectManager.GetComponent<Engine::TransformComponent>(parent).position_ << std::endl;
		frameToPrint = 0;
	}

	// collision status check
	static int frameCount_ = 0;

	if (++frameCount_ % 20 == 0 && !(frameToPrint > 100))
	{
		auto& collision1_ = gameObjectManager.GetComponent<Engine::CollisionComponent>(testObjectA_);
		auto& collision2_ = gameObjectManager.GetComponent<Engine::CollisionComponent>(testObjectB_);
		auto& transform1_ = gameObjectManager.GetComponent<Engine::TransformComponent>(testObjectA_);
		auto& transform2_ = gameObjectManager.GetComponent<Engine::TransformComponent>(testObjectB_);

		std::cout << "Frame " << frameCount_ << ":" << std::endl;

		std::cout << "Object A Position: " << transform1_.position_
				  << "| Collision Triggered: " << collision1_.IsTriggered() << std::endl;

		std::cout << "Object B Position: " << transform2_.position_
			      << "| Collision Triggered: " << collision2_.IsTriggered() << std::endl;

		std::cout << std::endl;
	}

	// Update All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

static void ExitGameLoop()
{
	// Save Level
	SerialiseExample();

	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
}