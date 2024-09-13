/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations for a base Component class that implements a
			common interface for all components in the engine.
\log        11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COMPONENT__ 
#define __COMPONENT__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// A base class to represent a component for a game object
	class Component
	{
		public:
			// Virtual destructor for component class.
			virtual ~Component() = default;

			// Returns the unique type index for the component
			std::type_index GetTypeIndex() const 
			{ 
				return std::type_index(typeid(*this)); 
			}
	};
}
#endif __COMPONENT__