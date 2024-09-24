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
	Engine::EventManager eventManager;
	Engine::ComponentManager componentManager;
	Engine::GameObjectManager gameObjectManager(componentManager);

	Engine::SystemServices services(gameObjectManager, componentManager, eventManager);
	Engine::SystemManager systemManager(services);
}

static void StartGameLoop()
{
	// Register Systems Sequentially
	systemManager.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");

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
	// Terminate All Systems
	systemManager.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager.Clear();
	componentManager.Clear();
	gameObjectManager.Clear();
	eventManager.Clear();
}