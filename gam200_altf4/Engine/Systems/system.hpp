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
	// A list of identifiers to call any system functions implemented in the interface. 
	enum class SystemMessageIdentifier : char
	{
		Initialise,
		Update,
		Terminate,
		PrintName
	};

	// A base class with a common interface for all systems in the engine
	class System
	{
		public:
			// Default constructor for system class
			System(std::string const& name) : name_(name) {}

			// Virtual destructor to ensure derived classes are properly cleaned up
			virtual ~System() = default;

			// Pure virtual function for system initialisation
			virtual void Initialise() = 0;

			// Pure virtual function for system update
			virtual void Update() = 0;

			// Pure virtual function for system termination and clean up
			virtual void Terminate() = 0;

			// Pure virtual function to receive messages from other systems
			virtual void ReceiveSystemMessage(std::string const& message) 
			{
				UNREFERENCED_PARAMETER(message);
			};

			// Pure virtual function to receive messages from other systems
			virtual void ReceiveSystemMessage(SystemMessageIdentifier messageId)
			{
				switch (messageId)
				{
					case SystemMessageIdentifier::Initialise:
						Initialise();
						break;

					case SystemMessageIdentifier::Update:
						Update();
						break;

					case SystemMessageIdentifier::Terminate:
						Terminate();
						break;

					case SystemMessageIdentifier::PrintName:
						std::cout << GetName() << std::endl;
						break;
				}
			}

			// Returns the unique type index for the system
			std::type_index GetTypeIndex() const { return std::type_index(typeid(*this)); }

			// Returns the name of the system
			std::string const& GetName() const { return name_; }

			// Deleted copy contructor for the system class.
			System(System const&) = delete;

			// Deleted copy assignment constructor for the system class.
			System& operator=(System const&) = delete;

		private:
			std::string const name_;
	};
}

#endif __SYSTEM__