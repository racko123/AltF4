/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       debug_draw_component.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the debug draw component,
			for drawing in debug mode.
@log		01/10/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "debug_draw_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{


	void DebugDrawComponent::SetColor(float r, float g, float b, float a)
	{
		color = glm::vec4{ r, g, b, a };
	}


	void DebugDrawComponent::DebugDrawLine()
	{
		modelRef = "square";
	}


	void DebugDrawComponent::DebugDrawCircle()
	{
		modelRef = "circle";
	}


	void DebugDrawComponent::DebugDrawDot()
	{
		modelRef = "dot";
	}

	void DebugDrawComponent::DebugDrawSquare()
	{
		modelRef = "square";
	}

	void DebugDrawComponent::SetPosition(const Vector2D& rhs_position)
	{
		position = rhs_position;
	}


	void DebugDrawComponent::SetScale(const Vector2D& rhs_scale)
	{
		scale = rhs_scale;
	}


	void DebugDrawComponent::SetRotation(const float& rhs_rotation)
	{
		rotation = rhs_rotation;
	}


}