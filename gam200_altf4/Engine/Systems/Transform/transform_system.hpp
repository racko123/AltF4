/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       transform_system.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the declaration for the Transform System. This system will 
			handle the transformations for all objects such as position, scale, rotation
			and parent child relationships.
\log        22/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __TRANSFORM_SYSTEM__
#define __TRANSFORM_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the system base class
#include "../system.hpp"

// Provides the transform component
#include "transform_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class TransformSystem : public System
	{
		public:
			// Parameterised constructor for transform system
			TransformSystem(Engine::ComponentManager& componentManager)
				: Engine::System("TransformSystem", componentManager) {}

			// Initialises the transform system.
			void Initialise() override;

			// Updates the transform system.
			void Update() override;

			// Terminates the transform system.
			void Terminate() override;

			// Sets the child transform to follow the parent with an offset.
			// Note that this will overwrite any position changes in child while it is following
			// its parent and you would need to set local position instead.
			void FollowParent(size_t parent, TransformComponent& child, Vector2D offset);

			// The child transform will stop following the parent.
			void StopFollow(TransformComponent& child);
	};
}

#endif __TRANSFORM_SYSTEM__