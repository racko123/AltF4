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

	// Preprocessor Macros for debug drawing
#define DEBUG_DRAW(index) \
    if (GAME_OBJECT_MANAGER.IsComponentActive<DebugDrawComponent>(index) == false) { \
        GAME_OBJECT_MANAGER.AddComponent<DebugDrawComponent>(index); \
    } \
    DebugDrawComponent& debugDraw = GAME_OBJECT_MANAGER.GetComponent<DebugDrawComponent>(index)

#define DEBUG_DRAW_LINE(presetColour, index, startPos, endPos, lineWidth) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawLine(presetColour, startPos, endPos, lineWidth); \
	}

#define DEBUG_DRAW_CIRCLE(presetColour, index, pos, radius, lineWidth) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawCircle(presetColour, pos, radius); \
	}

#define DEBUG_DRAW_DOT(presetColour, index, pos, dotScale) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawDot(presetColour, pos, dotScale); \
	}

#define DEBUG_DRAW_SQUARE(presetColour, index, pos, size) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawSquare(presetColour, pos, size); \
	}

	class DebugDrawComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//
		// Default constructor thaat initialize the model and shader ref to color
		DebugDrawComponent() 
			: modelRef(), shaderRef("color"), color() {}


		// Get the reference to the shader program
		const std::string& GetShaderRef() const { return shaderRef; };

		// get the reference to the model or mesh
		const std::string& GetModelRef() const { return modelRef; };

		// Get the color of the component
		const glm::vec4& GetColor() const { return color; };

		// Set the color of the component
		void SetColor(float r, float g, float b, float a);

		// Debug draws for each type
		void DebugDrawLine(PresetColour presetColour, Vector2D startPos, Vector2D endPos, float lineWidth = 10.0f);
		void DebugDrawCircle(PresetColour presetColour, Vector2D pos, float radius);
		void DebugDrawDot(PresetColour presetColour, Vector2D pos, float dotScale = 1.0f);
		void DebugDrawSquare(PresetColour presetColour, Vector2D pos, Vector2D size);

		//===================//
		// Data Member
		//===================//
		std::string modelRef;
		std::string shaderRef;
		glm::vec4 color{};
		Vector2D position{};
		Vector2D scale{};
		float rotation{};
	};
}


#endif// __DEBUG_DRAW_COMPONENT__