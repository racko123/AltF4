/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_system.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Graphics System. This system will 
			handle the rendering of texture.
@log		18/09/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __GRAPHICS_SYSTEM__ 
#define __GRAPHICS_SYSTEM__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Provides the system base class
#include "../system.hpp"
#include "renderer.hpp"
#include "texture_loader.hpp"
#include "texture_component.hpp"
#include "color_component.hpp"
#include "../Transform/transform_component.hpp"
#include "../../Debug/debug_draw_component.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class GraphicsSystem : public System
	{
		public:

		//===================//
		// Interface
		//===================//
		
		// Constructor for the graphics system. cm refers to componentManager
		using System::System;

		// Initialize the graphics system
		void Initialise() override;

		// System update
		void Update() override;

		// System termination and clean up
		void Terminate() override {};

		// Initialise all texture and color model
		void InitialiseModel();

		// Helper function to initialise texture model
		void InitialiseTextureModel(std::string textureName, GLuint textureUnit, GLuint textureID);
		// Helper function to initialise color model
		void InitialiseColorModel();

		// Initialise Square mesh. Note that Line mesh uses the same model. This is because glLineWidth()
		// is deprecated in OpenGL 4.5. To get lines of thicker width, a square mesh is used.
		// Use "line" and "square" to signal which type of mesh is intended to be used
		void InitialiseColorSquare();
		// Initialise Dot mesh
		void InitialiseColorDot();
		// Initialise Circle mesh
		void InitialiseColorCircle();


		// Initialise the shader program and store it in shaderProgramContainer
		void InitialiseShaderProgram();

		// Update the texture component and render it using position from transfrom component
		static void UpdateTextureComponent(TextureComponent& textureComponent, TransformComponent& transformComponent);

		// Update the color component and render it using position from transfrom component
		static void UpdateColorComponent(ColorComponent& colorComponent, TransformComponent& transformComponent);

		//// Update the debug component and render it using its own position
		static void UpdateDebugDrawComponent(DebugDrawComponent& debugDrawComponent);

		// Update the debug component position, scale and rotation from the transform component
		static void UpdateDebugDrawComponentWithTransform(TransformComponent& transformComponent, DebugDrawComponent& debugDrawComponent);

		// Calculate the transform of the transform component for the model_to_display matrix for rendering
		static glm::mat3 CalculateTransformationMatrix(TransformComponent&);

		// Calculate the transform of the debug component for the model_to_display matrix for rendering
		static glm::mat3 CalculateTransformationMatrix(DebugDrawComponent&);

		// Set up the debug event, where debug draw will be enabled or disabled with a button push
		void SetDebugEvent();

		// Model or Mesh 
		struct Model 
		{
			GLenum primitiveType_;
			GLuint primitiveCount;
			GLuint vaoID_;
			GLuint drawElementCount_;
			GLuint textureID_;
			GLuint textureUnit_;
		};

		//===================//
		// Data Member
		//===================//
		
		// Map container that holds all the model
		static std::unordered_map<std::string, Model> models_;

		// Map container that holds all the shader program
		static std::unordered_map<std::string, Shader> shaderProgramContainer_;

		// Bool to check if the system should debug draw
		static bool debugDraw;
	};

}









#endif /* __GRAPHICS_SYSTEM__  */