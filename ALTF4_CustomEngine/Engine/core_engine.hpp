/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core_engine.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu) %50
\co-author	Ang Jing Ting (a.jingting@digipen.edu) %50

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

// Provides the class to create a console for debug logging
#include "../Window/Console/console.hpp"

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

// Provides the function to load texture files
#include "Systems/Graphics/texture_loader.hpp"

// Provides the class to the serialiser manager
#include "Serialisation/serialise_manager.hpp"

// Provides the class to the scene manager
#include "Scenes/scene_manager.hpp"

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

//===================//
//	ENGINE
//===================//

// forward declaration to allow editor to access private members
namespace Editor
{
	class GameEditor;
}

namespace Engine
{
	class GameEngine
	{
		public:
			// Parameterised constructor for game engine
			GameEngine(size_t maxObjects = 1024);

			// Initialise managers and systems
			void Initialise();
			
			// Update managers and systems
			void Update();

			// Terminate managers and systems
			void Terminate();

			// Getters for managers
			EventManager& GetEventManager() { return eventManager_; }
			ComponentManager& GetComponentManager() { return componentManager_; }
			GameObjectManager& GetGameObjectManager() { return gameObjectManager_; }
			InputManager& GetInputManager() { return inputManager_; }
			SystemServices& GetServices() { return services_; }
			SystemManager& GetSystemManager() { return systemManager_; }
			SerialiseManager& GetSerialiseManager() { return serialiseManager_; }
			SceneManager& GetSceneManager() { return sceneManager_; }

		private:
			// Max objects that can be allocated
			size_t maxObjects_;

			// Engine managers
			EventManager eventManager_;
			ComponentManager componentManager_;
			GameObjectManager gameObjectManager_;
			InputManager inputManager_;		
			SerialiseManager serialiseManager_;
			SceneManager sceneManager_;
			SystemServices services_;
			SystemManager systemManager_;
	};
}
#endif// __CORE_ENGINE__