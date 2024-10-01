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

		void SetPosition(const Vector2D& position);
		void SetScale(const Vector2D& scale);
		void SetRotation(const float& rotation);
		void SetModel(const std::string& modelName);

		void DebugDrawLine();	
		void DebugDrawCircle(); 
		void DebugDrawDot();	
		std::string Serialize() override
		{
			return "";
		}

		// Deserialises the transform component from a string
		void Deserialize(std::string const& data) override
		{
			UNREFERENCED_PARAMETER(data);
		}

		//===================//
		// Data Member
		//===================//
		std::string modelRef;
		std::string shaderRef;
		glm::vec4 color{};
		Vector2D position{};
		Vector2D scale{};
		float rotation{};
		glm::mat3 modelToDisplayTransform{};
	};
}


#endif	// __DEBUG_DRAW_COMPONENT__