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

Engine::GameEngine::GameEngine(size_t maxObjects, DebugMode debugMode)
	:
	// No dependencies
	maxObjects_(maxObjects),
	debugMode_(debugMode),
	eventManager_(),
	assetManager_(),
	
	scriptingManager_(),
	performanceManager_(),
	componentManager_(maxObjects),
	graphicsManager_(),
	cameraManager_(),
	fontManager_(),
	audioManager_(),
	aiManager_(),

	// Require dependencies
	inputManager_(cameraManager_),
	gameObjectManager_(componentManager_, eventManager_, maxObjects),
	serialiseManager_(gameObjectManager_, cameraManager_),
	sceneManager_(gameObjectManager_, serialiseManager_, eventManager_),
	animationManager_(graphicsManager_, assetManager_),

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
		cameraManager_,
		animationManager_,
		fontManager_,
		aiManager_
	),
	systemManager_(services_)
{

}

Engine::GameEngine::~GameEngine()
{
	//Terminate();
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
	assetManager_.LoadFontFiles();

	// Setup graphics
	for (auto const& [textureName, textureData] : assetManager_.GetAllTextures())
	{
		graphicsManager_.InitialiseTextureModel(textureName, textureData.index);
	}
	graphicsManager_.InitialiseColorModel();

	// Load Sprite Sheets
	animationManager_.LoadAnimation();

	// Register Systems
	systemManager_.RegisterSystem<Engine::AudioSystem>("AudioSystem"); // needs to be before logic system for setup
	systemManager_.RegisterSystem<Engine::LogicSystem>("LogicSystem"); // as early as possible to set inital behaviour
	systemManager_.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager_.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");
	systemManager_.RegisterSystem<Engine::CollisionSystem>("CollisionSystem");
	systemManager_.RegisterSystem<Engine::TimerSystem>("TimerSystem");
	systemManager_.RegisterSystem<Engine::AnimationSystem>("AnimationSystem");
	systemManager_.RegisterSystem<Engine::CameraSystem>("CameraSystem");
	systemManager_.RegisterSystem<Engine::ForcesSystem>("ForcesSystem");
	systemManager_.RegisterSystem<Engine::AISystem>("AISystem");
	systemManager_.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);
}

void Engine::GameEngine::Update()
{
#if _DEBUG == false // for release mode only
	// input full fullscreen
	if (inputManager_.CheckKeyHeld(GLFW_KEY_LEFT_ALT) && inputManager_.CheckKeyTriggered(GLFW_KEY_ENTER))
	{
		if (Window::GLFWApplication::isFullscreen) Window::GLFWApplication::SetWindowed();
		else Window::GLFWApplication::SetFullscreen();
	}

	if (inputManager_.CheckKeyHeld(GLFW_KEY_LEFT_CONTROL) && 
		inputManager_.CheckKeyTriggered(GLFW_KEY_LEFT_ALT)) //&&
		//inputManager_.CheckKeyHeld(GLFW_KEY_DELETE))
	{
		Window::GLFWApplication::ForceMinimise();
	}
#else
	if (inputManager_.CheckKeyTriggered(GLFW_KEY_ESCAPE)) Window::GLFWApplication::mode = Window::LaunchMode::Editor;
#endif

	if (sceneManager_.GetCurrentGameState() == GameState::Playing)
	{
		// Update Inputs
		inputManager_.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

		// Update All Systems
		systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);
	}
}

void Engine::GameEngine::DebugDraw()
{
	// Debug Draw
	switch (debugMode_)
	{
	case DebugMode::Transform:
		systemManager_.SendSystemMessage<Engine::TransformSystem>(Engine::SystemMessageIdentifier::DrawDebug);
		break;

	case DebugMode::Collision:
		systemManager_.SendSystemMessage<Engine::CollisionSystem>(Engine::SystemMessageIdentifier::DrawDebug);
		break;

	case DebugMode::Physics:
		systemManager_.SendSystemMessage<Engine::PhysicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
		break;

	case DebugMode::Logic:
		systemManager_.SendSystemMessage<Engine::PhysicsSystem>(Engine::SystemMessageIdentifier::DrawDebug);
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
	// fontManager_.Clear();
	// performanceManager_.Clear();
	// cameraManager_.Clear();
	// sceneManager_.Clear();
	animationManager_.Clear();
	// serialiseManager_.Clear();
	// aiManager_.Clear();
	scriptingManager_.Clear();
	systemManager_.Clear();
	componentManager_.Clear();
	gameObjectManager_.Clear();
	eventManager_.Clear();
	inputManager_.Clear();
	assetManager_.Clear();
	graphicsManager_.Clear();
	audioManager_.Clear();
}