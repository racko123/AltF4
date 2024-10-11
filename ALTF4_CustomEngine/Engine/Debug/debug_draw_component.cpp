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
	DebugDrawType DebugDrawComponent::currentDebugDraw{ DebugDrawType::DebugDrawNone };

	void DebugDrawComponent::SetColor(float r, float g, float b, float a)
	{
		color = glm::vec4{ r, g, b, a };
	}


	void DebugDrawComponent::DebugDrawLine(PresetColour presetColour, Vector2D startPos, Vector2D endPos, float lineWidth)
	{
		modelRef = "square";
		Colour4D colour = Colour4D(presetColour);
		SetColor(colour.red, colour.green, colour.blue, 0.5f);
		Vector2D direction = endPos - startPos;
		scale.Set(ComputeLength(direction), lineWidth);
		rotation = -1.0f * atan2f(direction.y, direction.x) * (180.0f / PI);
		position = startPos + direction * 0.5f;
	}


	void DebugDrawComponent::DebugDrawCircle(PresetColour presetColour, Vector2D pos, float radius)
	{
		modelRef = "circle";
		Colour4D colour = Colour4D(presetColour);
		SetColor(colour.red, colour.green, colour.blue, 0.5f);
		scale.Set(radius, radius);
		rotation = 0;
		position = pos;
	}


	void DebugDrawComponent::DebugDrawDot(PresetColour presetColour, Vector2D pos, float dotScale)
	{
		modelRef = "dot";
		Colour4D colour = Colour4D(presetColour);
		SetColor(colour.red, colour.green, colour.blue, 0.5f);
		scale.Set(dotScale, dotScale);
		rotation = 0;
		position = pos;
	}

	void DebugDrawComponent::DebugDrawSquare(PresetColour presetColour, Vector2D pos, Vector2D size)
	{
		modelRef = "square";
		Colour4D colour = Colour4D(presetColour);
		SetColor(colour.red, colour.green, colour.blue, 0.5f);
		scale = size;
		rotation = 0;
		position = pos;
	}

}