/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_engine.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains implementations for Game Engine class.
\log		11/09/24 - Created file
			25/09/24 - Added GameEngine class definitions
*/
//========================================================================================//

//===================//
//	HEADERS
//===================//

#include "core_engine.hpp"

//===================//
//	DEFINITIONS
//===================//

Engine::GameEngine::GameEngine(size_t maxObjects)
	: maxObjects_(maxObjects),
	eventManager_(),
	componentManager_(maxObjects),
	gameObjectManager_(componentManager_, eventManager_, maxObjects),
	inputManager_(),
	serialiseManager_(gameObjectManager_),
	sceneManager_(gameObjectManager_, serialiseManager_, eventManager_),
	scriptingManager_(),
	assetManager_(gameObjectManager_, componentManager_),
	graphicsManager_(assetManager_),
	services_
	(
		gameObjectManager_, 
		componentManager_, 
		eventManager_, 
		inputManager_, 
		sceneManager_, 
		scriptingManager_, 
		assetManager_,
		graphicsManager_
	),
	systemManager_(services_)
{

}

void Engine::GameEngine::Initialise()
{
	// Set up Scripting Manager
	// Cpp scripts are statically linked
	scriptingManager_.LoadCppScripts(services_);
	// Lua scripts are dynamically loaded
	scriptingManager_.SetupLuaBindings(services_);
	scriptingManager_.LoadLuaScripts();

	// Register Systems
	systemManager_.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager_.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");
	systemManager_.RegisterSystem<Engine::CollisionSystem>("CollisionSystem");
	systemManager_.RegisterSystem<Engine::LogicSystem>("LogicSystem");
	systemManager_.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager_.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first
	
	// Update All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
}

void Engine::GameEngine::Terminate()
{
	// Terminate All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Terminate);

	// Clean Up
	systemManager_.Clear();
	componentManager_.Clear();
	gameObjectManager_.Clear();
	eventManager_.Clear();
	inputManager_.Clear();
}