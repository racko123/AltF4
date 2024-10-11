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

	// Preprocessor macro for initializing the DebugDrawComponent
#define DEBUG_DRAW(index) \
    if (GAME_OBJECT_MANAGER.IsComponentActive<DebugDrawComponent>(index) == false) { \
        GAME_OBJECT_MANAGER.AddComponent<DebugDrawComponent>(index); \
    } \
    DebugDrawComponent& debugDraw = GAME_OBJECT_MANAGER.GetComponent<DebugDrawComponent>(index)

	// Preprocessor macro for drawing a line using DebugDrawComponent
#define DEBUG_DRAW_LINE(type, presetColour, index, startPos, endPos, lineWidth) \
	if (type == DebugDrawComponent::currentDebugDraw) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawLine(presetColour, startPos, endPos, lineWidth); \
	}

	// Preprocessor macro for drawing a circle using DebugDrawComponent
#define DEBUG_DRAW_CIRCLE(type, presetColour, index, pos, radius, lineWidth) \
	if (type == DebugDrawComponent::currentDebugDraw) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawCircle(presetColour, pos, radius); \
	}

	// Preprocessor macro for drawing a dot using DebugDrawComponent
#define DEBUG_DRAW_DOT(type, presetColour, index, pos, dotScale) \
	if (type == DebugDrawComponent::currentDebugDraw) \
	{ \
		DEBUG_DRAW(index); \
		debugDraw.DebugDrawDot(presetColour, pos, dotScale); \
	}

	// Preprocessor macro for drawing a square using DebugDrawComponent
#define DEBUG_DRAW_SQUARE(type, presetColour, index, pos, size) \
	if (type == DebugDrawComponent::currentDebugDraw) \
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

		// Draw a line with the specified start and end positions, color, and line width
		void DebugDrawLine(PresetColour presetColour, Vector2D startPos, Vector2D endPos, float lineWidth = 10.0f);

		// Draw a circle with the specified position and radius
		void DebugDrawCircle(PresetColour presetColour, Vector2D pos, float radius);

		// Draw a dot at the specified position with the given scale
		void DebugDrawDot(PresetColour presetColour, Vector2D pos, float dotScale = 1.0f);

		// Draw a square at the specified position and size
		void DebugDrawSquare(PresetColour presetColour, Vector2D pos, Vector2D size);

		//===================//
		// Data Member
		//===================//

		// Reference to the model or mesh for this component
		std::string modelRef;

		// Reference to the shader program used for drawing
		std::string shaderRef;

		// RGBA color of the component
		glm::vec4 color{};

		// Position of the component in 2D space
		Vector2D position{};

		// Scale of the component in 2D space
		Vector2D scale{};

		// Rotation of the component in degrees
		float rotation{};

		// Check if the graphics system should debug draw specific types
		static DebugDrawType currentDebugDraw;
	};
}


#endif// __DEBUG_DRAW_COMPONENT__