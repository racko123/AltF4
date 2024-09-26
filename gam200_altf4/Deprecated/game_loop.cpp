////////////////////////////////////////////////////////////////////////////////////////////
// DEPRECATED                                                                             //
// A PLACEHOLDER IMPLEMENTATION FOR GAME LOOP                                             //
////////////////////////////////////////////////////////////////////////////////////////////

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
	size_t const MAX_SIZE = 10000;
	size_t const MAX_INSTANCES = 200;

	EventManager eventManager;
	ComponentManager componentManager(MAX_SIZE);
	GameObjectManager gameObjectManager(componentManager, MAX_SIZE);
	InputManager inputManager;

	SystemServices services(gameObjectManager, 
							componentManager, 
							eventManager, 
							inputManager);

	SystemManager systemManager(services);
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

	EventCallbackIdentifier id = eventManager.RegisterCallback([](EventContext const& e) { std::cout << e.GetContext<EventType::UserDefined>() << std::endl; });
	eventManager.Subscribe<EventType::UserDefined>(id);
	eventManager.Trigger<EventType::UserDefined>("Test");
}

static void UpdateGameLoop()
{
	// Update Inputs
	inputManager.ProcessInput(Window::GLFWApplication::ptrWindow_);

	// Escape to close the game
	if (inputManager.CheckKeyTriggered(GLFW_KEY_ESCAPE))
	{
		glfwSetWindowShouldClose(Window::GLFWApplication::ptrWindow_, GLFW_TRUE);
	}

	// WASD for movement 
	if (inputManager.CheckKeyPressed(GLFW_KEY_W))
	{
		componentManager.UpdateComponents<TransformComponent>([](TransformComponent& component)
			{
				component.position_ += Vector2D(0, -100) * services.GetDeltaTime();
			});
	}

	if (inputManager.CheckKeyPressed(GLFW_KEY_A))
	{
		componentManager.UpdateComponents<TransformComponent>([](TransformComponent& component)
			{
				component.position_ += Vector2D(-100, 0) * services.GetDeltaTime();
			});
	}

	if (inputManager.CheckKeyPressed(GLFW_KEY_S))
	{
		componentManager.UpdateComponents<TransformComponent>([](TransformComponent& component)
			{
				component.position_ += Vector2D(0, 100) * services.GetDeltaTime();
			});
	}

	if (inputManager.CheckKeyPressed(GLFW_KEY_D))
	{
		componentManager.UpdateComponents<TransformComponent>([](TransformComponent& component)
			{
				component.position_ += Vector2D(100, 0) * services.GetDeltaTime();
			});
	}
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
	inputManager.Clear();
}