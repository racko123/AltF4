/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		behaviour.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for a Behaviour base class that implements a
			common interface for all behaviours in the engine.
\log		12/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __BEHAVIOUR__ 
#define __BEHAVIOUR__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Includes for services system can access
#include "../system_services.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class Behaviour
	{
		public:
			// Parameterised constructor for dependencies
			Behaviour(Engine::SystemServices& services) : services_(services) {}

			// Pure virtual function for when Behaviour is added to object
			virtual void Start(GameObject identifier) = 0;

			// Pure virtual function for object update
			virtual void Update(GameObject identifier) = 0;

			// Pure virtual function for when Behaviour is removed from object
			virtual void Exit(GameObject identifier) = 0;

			// Virtual destructor for base classes
			virtual ~Behaviour() = default;

		protected:
			// Dependency for referencing system
			Engine::SystemServices& services_;
	};
}

#endif // end of __BEHAVIOUR__