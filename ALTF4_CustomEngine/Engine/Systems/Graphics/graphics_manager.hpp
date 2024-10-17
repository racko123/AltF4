/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_manager.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Graphics Manager. This system will
			handle the rendering of texture.
@log		18/10/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __GRAPHICS_MANAGER__ 
#define __GRAPHICS_MANAGER__ 

//===================//
//  HEADERS
//===================//
// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the system base class
#include "../system.hpp"
#include "renderer.hpp"


namespace Engine
{
	class GraphicsManager
	{
	public:

		//===================//
		// Interface
		//===================//
		GraphicsManager(AssetManager& assetManager);



		// Initialise the shader program and store it in shaderProgramContainer
		void InitialiseShaderProgram();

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


		static void DrawTexture(glm::mat3& transformMatrix, std::string model);

		static void DrawColor(glm::mat3& transformMatrix, std::string drawShape, glm::vec4& color);

		// Calculate the transform for the model_to_display matrix for rendering
		static glm::mat3 CalculateTransformationMatrix(Vector2D position, Vector2D scale, float rotation);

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
		AssetManager& assetManager_;
	};
}








#endif// __GRAPHICS_MANAGER__  