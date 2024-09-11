/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for a System base class that implements a
			common interface for all systems in the engine
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SYSTEM__ 
#define __SYSTEM__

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
	// A base class with a common interface for all systems in the engine
	class System
	{
		public:
			// Default constructor for system class
			System() = default;

			// Virtual destructor to ensure derived classes are properly cleaned up
			virtual ~System() = default;

			// Pure virtual function for system initialisation
			virtual void initialise() = 0;

			// Pure virtual function for system update
			virtual void update() = 0;

			// Pure virtual function for system termination and clean up
			virtual void terminate() = 0;

			// Pure virtual function to receive messages from other systems
			virtual void receiveMessage(std::string const& message) = 0;

			// Returns the unique type index for the system
			std::type_index getTypeIndex() const { return std::type_index(typeid(*this)); }

			// Deleted copy contructor for the system class.
			System(System const&) = delete;

			// Deleted copy assignment constructor for the system class.
			System& operator=(System const&) = delete;
	};
}

#endif __SYSTEM__