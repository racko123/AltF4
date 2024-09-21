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
#include "../Objects/transform_component.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class GraphicsSystem : public Engine::System
	{
		public:

		//===================//
		// Interface
		//===================//
		GraphicsSystem(Engine::ComponentManager& cm) 
			: Engine::System("GraphicsSystem", cm) {}

		void Initialise() override;

		// Pure virtual function for system update
		virtual void Update() override;

		// Pure virtual function for system termination and clean up
		virtual void Terminate() override {};

		// Initialise all texture and color model
		void InitialiseModel();
		// Helper function to initialise texture model
		void InitialiseTextureModel(std::string texture_name, GLuint texture_unit, GLuint textureID);
		// Helper function to initialose color model
		void InitialiseColorModel();
		// Initialise the shader program and store it in shaderProgramContainer
		void InitialiseShaderProgram();

		static void UpdateTextureComponent(TextureComponent& textureComponent, TransformComponent& transformComponent);
		static void UpdateColorComponent(ColorComponent& colorComponent, TransformComponent& transformComponent);

		static glm::mat3 CalculateTransformation(TransformComponent&);

		// Model or Mesh 
		struct Model 
		{
			GLenum primitive_type;
			GLuint primitive_cnt;
			GLuint vaoid;
			GLuint draw_cnt;
			GLuint texture_ID;
			GLuint texture_unit;
		};

		//===================//
		// Data Member
		//===================//
		
		// Map container that holds all the model
		static std::unordered_map<std::string, Model> models_;

		// Map container that holds all the shader program
		static std::unordered_map<std::string, Shader> shaderProgramContainer;

		bool transformCalculated{ false };
	};

}









#endif /* __GRAPHICS_SYSTEM__  */