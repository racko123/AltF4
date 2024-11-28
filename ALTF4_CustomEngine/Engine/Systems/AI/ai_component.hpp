/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_component.hpp
@author  	briantyuancheng.toh@digipen.edu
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
	enum class AIState : char
	{
		Roam,
		Attack
	};
	class AIComponent : public Engine::Component
	{
	public:
		AIComponent() : currentState(AIState::Roam) {}

		//std::vector<Vector2D> waypoints;
		//Vector2D destination;
		AIState currentState;
	};
}

#endif// __AI_COMPONENT__