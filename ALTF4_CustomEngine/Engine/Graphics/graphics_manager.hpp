/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_manager.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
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

// Helper class for asset manager for data
#include "../Assets/asset_manager.hpp"

// Helper class for font manager for font data
#include "../Font/font_manager.hpp"

// Reference to GLFW Application
#include "../../Window/Application/glfw_application.hpp"


//===================//
//  DECLARATION
//===================//

namespace Engine
{
	//enum RenderOrder : char
	//{
	//	BACKGROUND = 0,
	//	MIDDLEGROUND,
	//	FOREGROUND,
	//	DEBUG,
	//	UI
	//};

	class GraphicsManager
	{
	public:

		//===================//
		// Interface
		//===================//
		// Default constructor
		GraphicsManager();

		// Helper function to initialise texture model. For UV coordinate, bottom left is {0, 0} while top right is {1, 1}
		void InitialiseTextureModel
		(
			std::string textureName, 
			GLuint textureID, 
			Vector2D const& uvBottomLeft = Vector2D{0, 0}, 
			Vector2D const& uvTopRight = Vector2D{1.0, 1.0}
		);

		// Helper function to initialise texture model
		// void InitialiseTextureModel(std::string textureName, GLuint textureUnit, GLuint textureID);

		// Helper function to initialise color model
		void InitialiseColorModel();

		// Initialise Square mesh.
		void InitialiseColorSquare();

		// Initialise Line mesh.
		void InitialiseColorLine();

		// Initialise Dot mesh
		void InitialiseColorDot();

		// Initialise Circle mesh
		void InitialiseColorCircle();

		// Render with texture
		void DrawTexture(std::vector<glm::mat3> const& transformMatrix, std::string model, 
			Shader& componentShader, bool enablePostProcessing, bool enableLighting);

		// Render with particles
		void DrawParticle(glm::mat3 const& transformMatrix, int emissionType, int particleCount, int directions, 
			float particleSize, Color4D const& color, float threshold, float speed, glm::vec2 textureSize, Shader& componentShader);

		// Render with color
		void DrawColor(glm::mat3 const& transformMatrix, std::string drawShape, Color4D const& color, Shader& componentShader);

		// Render with Text
		//DrawText(text, vec(postion), scale, rotation, color, shader)
		void DrawText(FontLoader* currentFont, Vector2D position, TextComponent& textComponent, Shader& componentShader);

		// Draw a line with the specified start and end positions, color, and line width
		void DebugDrawLine
		(
			Shader& componentShader, 
			Vector2D startPos, 
			Vector2D endPos, 
			Matrix3x3 worldToNDCTransform,
			float lineWidth = 10.0f, 
			PresetColor presetcolor = PresetColor::COLOR_RED
		);

		// Draw a circle with the specified position and radius
		void DebugDrawCircle
		(
			Shader& componentShader, 
			Vector2D pos, 
			float radius, 
			Matrix3x3 worldToNDCTransform,
			PresetColor presetcolor = PresetColor::COLOR_RED
		);

		// Draw a dot at the specified position with the given scale
		void DebugDrawDot
		(
			Shader& componentShader, 
			Vector2D pos, 
			Matrix3x3 worldToNDCTransform,
			float dotScale = 1.0f, 
			PresetColor presetcolor = PresetColor::COLOR_RED
		);

		// Draw a square at the specified position and size
		void DebugDrawSquare
		(
			Shader& componentShader, 
			Vector2D pos, 
			Vector2D size, 
			Matrix3x3 worldToNDCTransform,
			float rotation = 0, 
			PresetColor presetcolor = PresetColor::COLOR_RED
		);


		// Calculate the transform for the model_to_display matrix for rendering
		Matrix3x3 CalculateTransformationMatrix(Vector2D position, Vector2D scale, float rotation, Matrix3x3 worldToNDCTransform);

		// Set currentShader pointer to null so that next frame it can check
		// with the shader program used.
		void ClearRender();

		// Clear the instanceTransformMatrix
		void ClearInstanceTransform();

		// Clear the models container
		void ClearModels();

		// Clear the varius containers 
		void Clear();

		// Reset Draw Call Number
		void ResetDrawCallCount();

		// Set object changed flag to true when new object has been added or removed 
		void ObjectChanged();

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

		// unique id for each texture
		GLuint textureUnit;
		// Map container that holds all the model	
		std::unordered_map<std::string, Model> models_;
		// The current shader program
		GLuint currentShader = std::numeric_limits<GLuint>().max();
		// The render layer
		std::unordered_map<std::string, std::vector<std::pair<std::string, size_t>>> renderLayer;
		// The render order
		//std::vector<std::string> const renderOrder
		//{ 	
		//	"0:DefaultLayer",
		//	"1:Background",
		//	"2:Middleground",
		//	"3:Foreground",
		//	"4:BackInterface", 
		//	"5:UserInterface",
		//	"6:FrontInterface",
		//	"7:Overlay", 
		//	"8:Cursor"
		//};
		//std::vector<const char*> renderOrderNames;
		std::vector<glm::mat3> instanceTransformMatrix;

		std::vector<glm::vec4> lightSourceColors;
		std::vector<glm::vec4> lightSources;

		// counts for draw calls
		GLuint drawCallTextCount;
		GLuint drawCallTextureCount;
		GLuint drawCallColorCount;
		GLuint drawCallCount;
		// Flag to see if new object has been added or removed
		bool objectChangedFlag;
	};
}








#endif// __GRAPHICS_MANAGER__  