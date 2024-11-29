/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_system.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains the declaration for the AI System. This system will 
			handle the enemy states.
\log        18/11/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __AI_SYSTEM__ 
#define __AI_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "../Transform/transform_component.hpp"
#include "ai_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{

	class AISystem : public System
	{
	public:

		using System::System;

		// pure virtual functions must be overidden in derived classes

		void Initialise() override;

		void Update() override;

		void Terminate() override;

	};
}

#endif // __AI_SYSTEM__ 