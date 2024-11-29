/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_component.hpp
@author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
@brief    	This file contains the definition for the ai component. It will contain
			the various information for the ai component to use.
@log		18/11/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AI_COMPONENT__ 
#define __AI_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Provides the common interface for all components
#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// current status for the ai state machine
	enum class AIState : char
	{
		Roam,
		Attack
	};

	// component that holds the current status of the ai state machine
	class AIComponent : public Component
	{
		public:
			// default constructor
			AIComponent() : currentState(AIState::Roam) {}

			//std::vector<Vector2D> waypoints;
			//Vector2D destination;

			// current state
			AIState currentState;
	};
}

#endif// __AI_COMPONENT__