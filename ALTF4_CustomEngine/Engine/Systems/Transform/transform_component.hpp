/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       transform_component.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains the declaration of the transform component that holds the
			object's position, rotation, scale and parent if any.
\log        22/09/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __TRANSFORM_COMPONENT__ 
#define __TRANSFORM_COMPONENT__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Component template
#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// Contains the properties of the objects such as position, scale and rotation
	class TransformComponent : public Component
	{
		// transform system have access to private members of transform component
		friend class TransformSystem;

		public:
			// Default constructor for the transform component
			TransformComponent() :
				tag(0), position(), scale(), rotation(0), parent(0), 
				followParent(false), localPosition() {}

			// The tag of the object.
			size_t tag;

			// The position of the object.
			Vector2D position;

			// The scale of the object.
			Vector2D scale;

			// The rotation of the object.
			float rotation;

			// The index to the parent object.
			// This is also the identifier used by the game object system.
			size_t parent;

			// Flag to indicate if it is following a parent transform.
			bool followParent;

			// The position offset of the object to its parent.
			Vector2D localPosition;
	};
}

#endif// __TRANSFORM_COMPONENT__