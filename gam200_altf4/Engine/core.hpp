/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		core.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file serves as the precompiled header for the core systems in the game 
			engine. It contains includes for project-specific headers and commonly used 
			scoped enums.
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CORE__ 
#define __CORE__

//===================//
//	WINDOWS API
//===================//

// Provides the class to create a console for debug logging
#include "../Window/Console/console.hpp"

// Provides the class to detect memory leaks
#include "../Window/Memory/memory_leak_detector.hpp"

// Provides the class to create a basic windows application
#include "../Window/Application/window_application.hpp"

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

#endif __CORE__