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

//FOR TESTING AUDIO ONLY
#include "Inputs/input_manager.hpp"
#include "Audio/audio_manager.hpp"

//===================//
//	DEFINITIONS
//===================//

//FOR TESTING AUDIO ONLY
namespace
{
	Engine::FMODChannelPtr channelPtr;
}
//FOR TESTING AUDIO ONLY

Engine::GameEngine::GameEngine(size_t maxObjects, DebugMode debugMode)
	: 
	// No dependencies
	maxObjects_(maxObjects),
	debugMode_(debugMode),
	eventManager_(),
	assetManager_(),	
	inputManager_(),	
	scriptingManager_(),
	performanceManager_(),
	componentManager_(maxObjects),	
	graphicsManager_(),
	cameraManager_(),

	// Require dependencies
	gameObjectManager_(componentManager_, eventManager_, maxObjects),
	serialiseManager_(gameObjectManager_),
	sceneManager_(gameObjectManager_, serialiseManager_, eventManager_),
	
	// System Services consolidate ALL managers
	// Dont define any managers after services
	services_
	(
		gameObjectManager_, 
		componentManager_, 
		eventManager_, 
		inputManager_, 
		sceneManager_, 
		scriptingManager_,
		performanceManager_,
		assetManager_,
		graphicsManager_,
		audioManager_,
		cameraManager_
	),
	systemManager_(services_)
{

}

Engine::GameEngine::~GameEngine()
{
	Terminate();
}

void Engine::GameEngine::Initialise()
{
	// Set up Scripting Manager
	// Cpp scripts are statically linked
	scriptingManager_.LoadCppScripts(services_);
	// Lua scripts are dynamically loaded
	scriptingManager_.SetupLuaBindings(services_);
	scriptingManager_.LoadLuaScripts();

	// Load assets
	assetManager_.LoadTextureFiles();
	assetManager_.LoadShaderFiles();
	assetManager_.LoadAudioFiles(audioManager_);
	
	// Setup graphics
	for (auto const& [textureName, textureId] : assetManager_.GetAllTextures())
	{
		graphicsManager_.InitialiseTextureModel(textureName, textureId);
	}
	graphicsManager_.InitialiseColorModel();

	// Register Systems
	systemManager_.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager_.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");
	systemManager_.RegisterSystem<Engine::CollisionSystem>("CollisionSystem");
	systemManager_.RegisterSystem<Engine::LogicSystem>("LogicSystem");
	systemManager_.RegisterSystem<Engine::TimerSystem>("TimerSystem");
	systemManager_.RegisterSystem<Engine::AnimationSystem>("AnimationSystem");
	systemManager_.RegisterSystem<Engine::CameraSystem>("CameraSystem");
	systemManager_.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	//FOR TESTING AUDIO ONLY
	channelPtr = audioManager_.CreateAudioChannel(assetManager_.GetMusic("Megalovania"));
	channelPtr->setVolume(0.3f);
	channelPtr->setPaused(true);
}

void Engine::GameEngine::Update()
{
	// Update Inputs
	inputManager_.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

	// Update All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);

	//FOR TESTING AUDIO ONLY
	if (inputManager_.CheckKeyTriggered(GLFW_KEY_Q))
	{
		audioManager_.PlayAudioOneShot(assetManager_.GetSound("Roblox_Oof"), 0.5f);
	}

	if (inputManager_.CheckKeyTriggered(GLFW_KEY_P))
	{
		bool state;
		channelPtr->getPaused(&state);
		channelPtr->setPaused(!state);
	}
}

void Engine::GameEngine::DebugDraw()
{
	// Debug Draw
	switch (debugMode_)
	{
		case DebugMode::Transform:
			systemManager_.SendSystemMessage<Engine::TransformSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			systemManager_.SendSystemMessage<Engine::GraphicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			break;

		case DebugMode::Collision:
			systemManager_.SendSystemMessage<Engine::CollisionSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			systemManager_.SendSystemMessage<Engine::GraphicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			break;

		case DebugMode::Physics:
			systemManager_.SendSystemMessage<Engine::PhysicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			systemManager_.SendSystemMessage<Engine::GraphicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			break;

		case DebugMode::Logic:
			systemManager_.SendSystemMessage<Engine::PhysicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			systemManager_.SendSystemMessage<Engine::GraphicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
			break;

		case DebugMode::Enabled:
			systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::DrawDebug);
			break;

		default:
		case DebugMode::Disabled:
			/* No debug to draw */
			break;
	}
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
	assetManager_.Clear();
	graphicsManager_.Clear();
}