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
	inputManager_(),	
	scriptingManager_(),
	performanceManager_(),
	componentManager_(maxObjects),	
	graphicsManager_(),
	cameraManager_(),

	// Require dependencies
	gameObjectManager_(componentManager_, eventManager_, maxObjects),
	serialiseManager_(gameObjectManager_, cameraManager_),
	sceneManager_(gameObjectManager_, serialiseManager_, eventManager_),
	animationManager_(graphicsManager_),
	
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
		animationManager_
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

	//// ANIMAATION LOAD DEBUG TEST CODE : TO BE DELETED 
	//GLuint id = assetManager_.GetTexture("slime_spritesheet");
	//std::vector<int> indice{ 0, 1 };
	//animationManager_.AddAnimationFromSprite("walk", id, 12, 2, indice);
	//auto it = graphicsManager_.models_.find("walk_1");
	//if (it == graphicsManager_.models_.end())
	//{
	//	std::cout << "fail";
	//}
	//else
	//{
	//	std::cout << "Yes" << std::endl;
	//}


	// Setup graphics
	for (auto const& [textureName, textureId] : assetManager_.GetAllTextures())
	{
		graphicsManager_.InitialiseTextureModel(textureName, textureId);
	}
	graphicsManager_.InitialiseColorModel();

	// Register Systems
	systemManager_.RegisterSystem<Engine::TransformSystem>("TransformSystem");
	systemManager_.RegisterSystem<Engine::ForcesSystem>("ForcesSystem");
	systemManager_.RegisterSystem<Engine::PhysicsSystem>("PhysicsSystem");
	systemManager_.RegisterSystem<Engine::CollisionSystem>("CollisionSystem");
	systemManager_.RegisterSystem<Engine::LogicSystem>("LogicSystem");
	systemManager_.RegisterSystem<Engine::TimerSystem>("TimerSystem");
	systemManager_.RegisterSystem<Engine::AnimationSystem>("AnimationSystem");
	systemManager_.RegisterSystem<Engine::CameraSystem>("CameraSystem");
	systemManager_.RegisterSystem<Engine::AudioSystem>("AudioSystem");
	systemManager_.RegisterSystem<Engine::GraphicsSystem>("GraphicsSystem"); // must be last

	// Initialise All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Initialise);

	// Print the Name for All Systems
	systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::PrintName);

	fontManager_.LoadFonts("Handwriting1", 48);
}

void Engine::GameEngine::Update()
{
	if (sceneManager_.GetCurrentGameState() == GameState::Playing)
	{
		// Update Inputs
		inputManager_.ProcessInput(Window::GLFWApplication::ptrWindow); // must be first

		// Update All Systems
		systemManager_.SendSystemMessageToAll(Engine::SystemMessageIdentifier::Update);

		//PLACEHOLDER_TextRendering::DrawText(*fontManager_.getFont("Handwriting1"), "Testing", PresetColor::COLOR_WHITE, assetManager_.GetShader("text"), 300, Vector2D(300, 300));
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
	systemManager_.Clear();
	componentManager_.Clear();
	gameObjectManager_.Clear();
	eventManager_.Clear();
	inputManager_.Clear();
	assetManager_.Clear();
	graphicsManager_.Clear();
}