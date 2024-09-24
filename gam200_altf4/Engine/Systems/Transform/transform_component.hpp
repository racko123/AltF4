/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       transform_component.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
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

// In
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
				tag_(0), position_(), scale_(), rotation_(0), parent_(0), 
				followParent_(false), localPosition_() {}

			// Serialises the transform component and returns a string
			std::string Serialize() override 
			{ 
				return ""; 
			}

			// Deserialises the transform component from a string
			void Deserialize(std::string const& data) 
			{ 
				UNREFERENCED_PARAMETER(data); 
			}

			// The tag of the object.
			size_t tag_;

			// The position of the object.
			Vector2D position_;

			// The scale of the object.
			Vector2D scale_;

			// The rotation of the object.
			float rotation_;

			// The index to the parent object.
			// This is also the identifier used by the game object system.
			size_t parent_;

			// Flag to indicate if it is following a parent transform.
			bool followParent_;

			// The position offset of the object to its parent.
			Vector2D localPosition_;
	};
}

#endif