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

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class Behaviour
	{
		public:
			// Pure virtual function for when Behaviour is added to object
			virtual void Start(size_t identifier) = 0;

			// Pure virtual function for object update
			virtual void Update(size_t identifier) = 0;

			// Pure virtual function for when Behaviour is removed from object
			virtual void Exit(size_t identifier) = 0;

			// Virtual destructor for base classes
			virtual ~Behaviour() = default;
	};
}

#endif // end of __BEHAVIOUR__