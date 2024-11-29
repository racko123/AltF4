/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		logic_system.hpp
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the declaration for the Logic System. This system will
			handle the registeration, starting and update for behaviours of objects.
@log		12/10/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __LOGIC_SYSTEM__ 
#define __LOGIC_SYSTEM__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the system interface
#include "../system.hpp"

// Provides the logic component class
#include "logic_component.hpp"

// Provides the data component class
#include "data_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class LogicSystem : public System
	{
		// Forawrd System constructor
		using System::System;

		public:
			// Initialise the logic system. This will register the components and behaviours
			void Initialise() override;

			// Update the logic system. This will update all logic components with behaviours
			void Update() override;

			// Terminate the logic system.
			void Terminate() override;			
	};
}

#endif // end of __LOGIC_SYSTEM__