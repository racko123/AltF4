/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for a System base class that implements a
			common interface for all systems in the engine.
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

// Includes for services system can access
#include "system_services.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	// A list of identifiers to call any system functions implemented in the interface. 
	enum class SystemMessageIdentifier : char
	{
		Initialise,
		Update,
		Terminate,
		PrintName,
		DrawDebug
	};

	// A base class with a common interface for all systems in the engine
	// A derived system class must define Initialise(), Update(), Terminate() and
	// either forward construction of system via using System::System or explicitely
	// define a constructor that passes SystemService& as the only variable.
	class System
	{
		// System Manager has full access to this class
		friend class SystemManager;

		public:
			// Parameterised constructor for system class
			System(SystemServices& services);

			// Virtual destructor to ensure derived classes are properly cleaned up
			virtual ~System() = default;

			// Pure virtual function for system initialisation
			virtual void Initialise() = 0;

			// Pure virtual function for system update
			virtual void Update() = 0;
			
			// Virtual function for drawing debug information for the system
			// Note that derived systems may choose not to implement this function
			// This is meant for drawing debug information such as collisions, velocities
			virtual void DrawDebug() { /* Placeholder: Include draw functions here for override */ };

			// Pure virtual function for system termination and clean up
			virtual void Terminate() = 0;

			// Function to receive messages from other systems
			void ReceiveSystemMessage(SystemMessageIdentifier messageId);

			// Returns the name of the system
			std::string const& GetName() const { return name_; }

			// Returns the unique type index for the system
			std::type_index const& GetTypeIndex() const { return typeIndex_; }

			// Deleted copy contructor for the system class.
			System(System const&) = delete;

			// Deleted copy assignment constructor for the system class.
			System& operator=(System const&) = delete;

		protected:
			// Name of the system
			std::string name_;

			// Reference to the service wrapper class
			SystemServices& services_;

			// Type index of the system.
			std::type_index typeIndex_;

		private:
			// Sets the name of the system
			void SetName(std::string const& name) { name_ = name; }
	};
}

#endif// __SYSTEM__