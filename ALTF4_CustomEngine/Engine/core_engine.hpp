/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_engine.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)	| 50%
\co-author	Ang Jing Ting (a.jingting@digipen.edu)		| 50%

\brief		This file serves as the precompiled header for the core systems in the game
			engine. It contains includes for project-specific headers, commonly used
			scoped enums and the Game Engine class that encapsulates the core systems.
\log		11/09/24 - Created file
			25/09/24 - Added GameEngine class
*/
//========================================================================================//

// Header Guard
#ifndef __CORE_ENGINE__ 
#define __CORE_ENGINE__

//===================//
//	IMGUI API
//===================//

// Provides a helper class to load ImGui
#include "../Window/ImGui/imgui_helper.hpp"

//===================//
//	WINDOWS API
//===================//

// Provides the class to create a basic GLFW windows application
#include "../Window/Application/glfw_application.hpp"

//===================//
//	MANAGERS
//===================//

// Provides the class to manage systems
#include "Systems/system_manager.hpp"

// Provides the class to manage game components
#include "Components/component_manager.hpp"

// Provides the class to manage game objects
#include "Objects/game_object_manager.hpp"

// Provides the class to manage inputs
#include "Inputs/input_manager.hpp"

// Provides the class to manage and create events with callbacks
#include "Events/event_manager.hpp"

// Provides the class to the serialiser manager
#include "Serialisation/serialise_manager.hpp"

// Provides the class to the scene manager
#include "Scenes/scene_manager.hpp"

// Provides the class to the graphics manager
#include "Graphics/graphics_manager.hpp"

// Provides the class to the scripting manager
#include "Scripting/scripting_manager.hpp"

// Provides the class to the performance viewer manager
#include "Performance/performance_viewer_manager.hpp"

// Provides the class to the asset manager
#include "Assets/asset_manager.hpp"

// Provides the class to the audio manager
#include "Audio/audio_manager.hpp"

// Provides the class to the audio manager
#include "Camera/camera_manager.hpp"

// Provides the class to the font manager
#include "Font/font_manager.hpp"

// Provides the class to the AI manager
#include "AI/ai_manager.hpp"

//===================//
//	SYSTEMS
//===================//

// Provides the class to the graphics system
#include "Systems/Graphics/graphics_system.hpp"

// Provides the class to the transform system
#include "Systems/Transform/transform_system.hpp"

// Provides the class to the collision system
#include "Systems/Collision/collision_system.hpp"

// Provides the class to the physics system
#include "Systems/Physics/physics_system.hpp"

// Provides the class to the logic system
#include "Systems/Logic/logic_system.hpp"

// Provides the class to the timer system
#include "Systems/Timer/timer_system.hpp"

// Provides the class to the animation system
#include "Systems/Animation/animation_system.hpp"

// Provides the class to the camera system
#include "Systems/Camera/camera_system.hpp"

// Provides the class to the audio system
#include "Systems/Audio/audio_system.hpp"

// Provides the class to the forces system
#include "Systems/Physics/forces_system.hpp"

// Provides the class to the AI system
#include "Systems/AI/ai_system.hpp"

//===================//
//	ENGINE
//===================//

namespace Engine
{
	enum class DebugMode : char
	{
		Transform,
		Collision,
		Physics,
		Logic,
		Enabled,	// debug draw for all systems
		Disabled	// default setting, nothing is drawn
	};

	class GameEngine
	{
	public:
		// Parameterised constructor for game engine
		GameEngine(size_t maxObjects = 1024, DebugMode debugMode = DebugMode::Disabled);

		// Destructor to automatically call Terminate() when Game Engine goes out of scope
		~GameEngine();

		// Initialise managers and systems
		void Initialise();

		// Update managers and systems
		void Update();

		// Draw debug information for systems
		void DebugDraw();

		// Terminate managers and systems
		// Handled by destructor and does not need to be manually called
		void Terminate();

		// Getter for EventManager
		EventManager& GetEventManager() { return eventManager_; }

		// Getter for ComponentManager
		ComponentManager& GetComponentManager() { return componentManager_; }

		// Getter for GameObjectManager
		GameObjectManager& GetGameObjectManager() { return gameObjectManager_; }

		// Getter for InputManager
		InputManager& GetInputManager() { return inputManager_; }

		// Getter for SerialiseManager
		SerialiseManager& GetSerialiseManager() { return serialiseManager_; }

		// Getter for SceneManager
		SceneManager& GetSceneManager() { return sceneManager_; }

		// Getter for SystemServices
		SystemServices& GetServices() { return services_; }

		// Getter for SystemManager
		SystemManager& GetSystemManager() { return systemManager_; }

		// Getter for ScriptingManager
		ScriptingManager& GetScriptingManager() { return scriptingManager_; }

		// Setter for Debug Mode to tell the engine to draw debug information if enabled.
		void SetDebugMode(DebugMode debugMode) { debugMode_ = debugMode; }

		// Getter for PerformanceManager
		PerformanceViewer& GetPerformanceViewer() { return performanceManager_; }

		// Getter for AssetManager
		AssetManager& GetAssetManager() { return assetManager_; }

		// Getter for GraphicsManager
		GraphicsManager& GetGraphicsManager() { return graphicsManager_; }

		// Getter for AnimationManager
		AnimationManager& GetAnimationManager() { return animationManager_; }

		// Getter for AudioManager
		AudioManager& GetAudioManager() { return audioManager_; }

		// Getter for CameraManager
		CameraManager& GetCameraManager() { return cameraManager_; }

		// Getter for CameraManager
		FontManager& GetFontManager() { return fontManager_; }

		// Getter for CameraManager
		AIManager& GetAIManager() { return aiManager_; }

		// Getter for AnimationManager
		AnimationManager& GetAnimationManager() { return animationManager_; }

	private:
		// Max objects that can be allocated
		size_t maxObjects_;

		// Mode for debugging
		DebugMode debugMode_;

		// Engine managers
		// Requires no dependencies
		EventManager eventManager_;
		AssetManager assetManager_;
		InputManager inputManager_;
		ScriptingManager scriptingManager_;
		PerformanceViewer performanceManager_;
		ComponentManager componentManager_;
		AudioManager audioManager_;
		CameraManager cameraManager_;
		FontManager fontManager_;

		// Requires Depedencies
		GameObjectManager gameObjectManager_;
		SerialiseManager serialiseManager_;
		SceneManager sceneManager_;
		GraphicsManager graphicsManager_;
		AnimationManager animationManager_;
		AIManager aiManager_;

		// System Services consolidate ALL managers
		// Dont define any managers after services
		SystemServices services_;
		SystemManager systemManager_;
	};
}
#endif// __CORE_ENGINE__