/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       debug_draw_component.hpp
@author  	Ang Jing Ting (a.jingting@digipen.edu)
@brief    	This file contains the declaration for the debug draw component,
			for drawing in debug mode.
@log		01/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __DEBUG_DRAW_COMPONENT__ 
#define __DEBUG_DRAW_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Provides the common interface for all components
#include "../../Precompiled/pch.hpp"
#include "../Components/component.hpp"


//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	enum class DebugDrawType : char
	{
		DebugDrawNone,
		DebugDrawCollider,
		DebugDrawVelocity
	};
	static DebugDrawType currentDebugDraw{DebugDrawType::DebugDrawNone};
}


#endif// __DEBUG_DRAW_COMPONENT__