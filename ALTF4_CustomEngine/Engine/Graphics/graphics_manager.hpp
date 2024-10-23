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
#include "../../Precompiled/pch.hpp"

// Asset Manager reference
#include "../Assets/asset_manager.hpp"

// Helper class for rendering
#include "renderer.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class GraphicsManager
	{
	public:

		//===================//
		// Interface
		//===================//
		// Parameterized constructor that takes in the asset manager for the texture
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

		// Render with texture
		static void DrawTexture(std::vector<glm::mat3>& transformMatrix, std::string model);

		// Render with color
		static void DrawColor(glm::mat3& transformMatrix, std::string drawShape, glm::vec4 const& color);

		// Draw a line with the specified start and end positions, color, and line width
		static void DebugDrawLine(Vector2D startPos, Vector2D endPos, float lineWidth = 10.0f, PresetColor presetcolor = PresetColor::COLOR_RED);

		// Draw a circle with the specified position and radius
		static void DebugDrawCircle(Vector2D pos, float radius, PresetColor presetcolor = PresetColor::COLOR_RED);

		// Draw a dot at the specified position with the given scale
		static void DebugDrawDot(Vector2D pos, float dotScale = 1.0f, PresetColor presetcolor = PresetColor::COLOR_RED);

		// Draw a square at the specified position and size
		static void DebugDrawSquare(Vector2D pos, Vector2D size, float rotation = 0, PresetColor presetcolor = PresetColor::COLOR_RED);

		// Calculate the transform for the model_to_display matrix for rendering
		static glm::mat3 CalculateTransformationMatrix(Vector2D position, Vector2D scale, float rotation);

		// Set currentShader pointer to null so that next frame it can check
		// with the shader program used.
		static void ClearRender();

		static void ClearInstanceTransform();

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
		static Shader* currentShader;
		static std::unordered_map <std::string, std::vector<std::pair<std::string, size_t>>> renderLayer;
		static std::vector<std::string> renderOrder;
		static std::vector<glm::mat3> instanceTransformMatrix;
		
		// Reference to asset manager for the assets
		AssetManager& assetManager_;
	};
}








#endif// __GRAPHICS_MANAGER__  