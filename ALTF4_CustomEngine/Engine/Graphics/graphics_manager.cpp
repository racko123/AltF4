/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_manager.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Graphics Manager. This system will
			handle the rendering of texture.
@log		18/10/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "graphics_manager.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	GraphicsManager::GraphicsManager()
	{
		renderOrderNames = { "[0] Background", "[1] Middleground", "[2] Foreground", "[3] UI" };
		renderOrder = { BACKGROUND, MIDDLEGROUND, FOREGROUND, UI };
		for (RenderOrder order : renderOrder)
		{
			renderLayer.emplace(order, std::vector<std::pair<std::string, size_t>>());
		}
	}


	void Engine::GraphicsManager::InitialiseTextureModel(std::string textureName, GLuint textureID)
	{
		// unique id for each texture
		static GLuint textureUnit = 0;
		++textureUnit;

		// vertex position attributes
		std::array<glm::vec2, 4> positionVertex
		{
			glm::vec2(0.5f, -0.5f),				// btm right	0
			glm::vec2(0.5f, 0.5f),				// top right	1
			glm::vec2(-0.5f, 0.5f),				// top left		2
			glm::vec2(-0.5f, -0.5f)				// btm left		3
		};


		// texture coordinate attributes
		std::array<glm::vec2, 4> textureVertex
		{
			glm::vec2(1.0f, 0.0f),				// btm right
			glm::vec2(1.0f, 1.0f),				// top right
			glm::vec2(0.0f, 1.0f),				// top left	
			glm::vec2(0.0f, 0.0f)				// btm left	
		};

		// Need indices for triangle strip
		std::vector<GLushort> indices{ 2, 3, 1, 0 };

		// Set up the VBO (vertex buffer object)
		GLsizei positionDataOffset = 0;
		GLsizei positionAttributeSize = sizeof(glm::vec2);
		GLsizei positionDataSize = positionAttributeSize * static_cast<GLsizei>(positionVertex.size());

		GLsizei textureDataOffset = positionDataSize;
		GLsizei textureAttributeSize = sizeof(glm::vec2);
		GLsizei textureDataSize = textureAttributeSize * static_cast<GLsizei>(textureVertex.size());

		// VBO handle
		GLuint vboHandle;
		glCreateBuffers(1, &vboHandle);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vboHandle,
			positionDataSize + textureDataSize,
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vboHandle,
			positionDataOffset,
			positionDataSize,
			positionVertex.data()
		);

		// Texture Coordinate data
		glNamedBufferSubData
		(
			vboHandle,
			textureDataOffset,
			textureDataSize,
			textureVertex.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO, EBO and VBO
		glCreateVertexArrays(1, &model.vaoID_);
		glEnableVertexArrayAttrib(model.vaoID_, 0);
		glVertexArrayVertexBuffer(model.vaoID_, 0, vboHandle, positionDataOffset, positionAttributeSize);
		glVertexArrayAttribFormat(model.vaoID_, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoID_, 0, 0);

		glEnableVertexArrayAttrib(model.vaoID_, 1);
		glVertexArrayVertexBuffer(model.vaoID_, 1, vboHandle, textureDataOffset, textureAttributeSize);
		glVertexArrayAttribFormat(model.vaoID_, 1, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoID_, 1, 1);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitiveType_ = GL_TRIANGLE_STRIP;
		model.drawElementCount_ = static_cast<GLuint>(indices.size());			// number of vertices
		model.primitiveCount = 2;										// number of primitives

		// EBO is needed as it is indexed based 
		GLuint ebo_hdl;
		glCreateBuffers(1, &ebo_hdl);
		glNamedBufferStorage
		(
			ebo_hdl,
			sizeof(GLushort) * model.drawElementCount_,
			reinterpret_cast<GLvoid*>(indices.data()),
			GL_DYNAMIC_STORAGE_BIT
		);

		glVertexArrayElementBuffer(model.vaoID_, ebo_hdl);
		glBindVertexArray(0);

		model.textureID_ = textureID;
		model.textureUnit_ = textureUnit;
		glBindTextureUnit(textureUnit, textureID);

		models_[textureName] = model;
	}


	void Engine::GraphicsManager::InitialiseColorModel()
	{
		InitialiseColorSquare();
		InitialiseColorLine();
		InitialiseColorDot();
		InitialiseColorCircle();
	}


	void Engine::GraphicsManager::InitialiseColorSquare()
	{
		// Vertex position attributes
		std::array<glm::vec2, 4> positionVertex
		{
			glm::vec2(0.5f, -0.5f),                // btm right  0
			glm::vec2(0.5f, 0.5f),                 // top right  1
			glm::vec2(-0.5f, 0.5f),                // top left   2
			glm::vec2(-0.5f, -0.5f)                // btm left   3
		};

		// Need indices for triangle strip
		std::vector<GLushort> indices{ 2, 3, 1, 0 };

		// Set up the VBO (vertex buffer object)
		GLsizei positionDataOffset = 0;
		GLsizei positionAttributeSize = sizeof(glm::vec2);
		GLsizei positionDataSize = positionAttributeSize * static_cast<GLsizei>(positionVertex.size());

		// VBO handle
		GLuint vboHandle;
		glCreateBuffers(1, &vboHandle);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vboHandle,
			positionDataSize,
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vboHandle,
			positionDataOffset,
			positionDataSize,
			positionVertex.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO and VBO
		glCreateVertexArrays(1, &model.vaoID_);
		glEnableVertexArrayAttrib(model.vaoID_, 0);
		glVertexArrayVertexBuffer(model.vaoID_, 0, vboHandle, positionDataOffset, positionAttributeSize);
		glVertexArrayAttribFormat(model.vaoID_, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoID_, 0, 0);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitiveType_ = GL_TRIANGLE_STRIP;
		model.drawElementCount_ = static_cast<GLuint>(indices.size());           // number of vertices
		model.primitiveCount = 2;                                       // number of primitives

		// EBO is needed as it is indexed based
		GLuint ebo_hdl;
		glCreateBuffers(1, &ebo_hdl);
		glNamedBufferStorage
		(
			ebo_hdl,
			sizeof(GLushort) * model.drawElementCount_,
			reinterpret_cast<GLvoid*>(indices.data()),
			GL_DYNAMIC_STORAGE_BIT
		);

		glVertexArrayElementBuffer(model.vaoID_, ebo_hdl);
		glBindVertexArray(0);

		models_["square"] = model;
	}


	void Engine::GraphicsManager::InitialiseColorLine()
	{
		// Vertex position attributes
		std::array<glm::vec2, 2> positionVertex
		{
			glm::vec2(-0.5f, 0.0f),					// start point
			glm::vec2(0.5f, 0.0f)					// end point
		};

		// Set up the VBO (vertex buffer object)
		GLsizei positionDataOffset = 0;
		GLsizei positionAttributeSize = sizeof(glm::vec2);
		GLsizei positionDataSize = positionAttributeSize * static_cast<GLsizei>(positionVertex.size());

		// VBO handle
		GLuint vboHandle;
		glCreateBuffers(1, &vboHandle);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vboHandle,
			positionDataSize,
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vboHandle,
			positionDataOffset,
			positionDataSize,
			positionVertex.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO and VBO
		glCreateVertexArrays(1, &model.vaoID_);
		glEnableVertexArrayAttrib(model.vaoID_, 0);
		glVertexArrayVertexBuffer(model.vaoID_, 0, vboHandle, positionDataOffset, positionAttributeSize);
		glVertexArrayAttribFormat(model.vaoID_, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoID_, 0, 0);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitiveType_ = GL_LINES;
		model.drawElementCount_ = static_cast<GLuint>(positionVertex.size());           // number of vertices
		model.primitiveCount = 1;														// number of primitives

		models_["line"] = model;
	}


	void Engine::GraphicsManager::InitialiseColorDot()
	{
		// Vertex position attributes
		std::array<glm::vec2, 1> positionVertex
		{
			glm::vec2(0.0f, 0.0f)
		};

		// Set up the VBO (vertex buffer object)
		GLsizei positionDataOffset = 0;
		GLsizei positionAttributeSize = sizeof(glm::vec2);
		GLsizei positionDataSize = positionAttributeSize * static_cast<GLsizei>(positionVertex.size());

		// VBO handle
		GLuint vboHandle;
		glCreateBuffers(1, &vboHandle);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vboHandle,
			positionDataSize,
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vboHandle,
			positionDataOffset,
			positionDataSize,
			positionVertex.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO and VBO
		glCreateVertexArrays(1, &model.vaoID_);
		glEnableVertexArrayAttrib(model.vaoID_, 0);
		glVertexArrayVertexBuffer(model.vaoID_, 0, vboHandle, positionDataOffset, positionAttributeSize);
		glVertexArrayAttribFormat(model.vaoID_, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoID_, 0, 0);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitiveType_ = GL_POINTS;
		model.drawElementCount_ = static_cast<GLuint>(positionVertex.size());           // number of vertices
		model.primitiveCount = model.drawElementCount_;									// number of primitives

		models_["dot"] = model;
	}


	void Engine::GraphicsManager::InitialiseColorCircle()
	{
		int slices = 50;
		std::vector<glm::vec2> positionVertex;
		positionVertex.reserve(slices + 2);
		positionVertex.emplace_back(0.0f, 0.0f);
		for (int i{}; i < slices; ++i)
		{
			float radianAngle = i * 2.0f * glm::pi<float>() / slices;
			// 0.5f * cos(angle) as we are using radius = 0.5f, to make the circle a unit circle with diameter 1
			positionVertex.emplace_back(glm::vec2{ 0.5f * cos(radianAngle), 0.5f * sin(radianAngle) });
		}
		positionVertex.emplace_back(positionVertex[1]);

		// Set up the VBO (vertex buffer object)
		GLsizei positionDataOffset = 0;
		GLsizei positionAttributeSize = sizeof(glm::vec2);
		GLsizei positionDataSize = positionAttributeSize * static_cast<GLsizei>(positionVertex.size());

		// VBO handle
		GLuint vboHandle;
		glCreateBuffers(1, &vboHandle);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vboHandle,
			positionDataSize,
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vboHandle,
			positionDataOffset,
			positionDataSize,
			positionVertex.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO and VBO
		glCreateVertexArrays(1, &model.vaoID_);
		glEnableVertexArrayAttrib(model.vaoID_, 0);
		glVertexArrayVertexBuffer(model.vaoID_, 0, vboHandle, positionDataOffset, positionAttributeSize);
		glVertexArrayAttribFormat(model.vaoID_, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoID_, 0, 0);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitiveType_ = GL_TRIANGLE_FAN;
		model.drawElementCount_ = static_cast<GLuint>(positionVertex.size());           // number of vertices
		model.primitiveCount = slices;													// number of primitives

		models_["circle"] = model;
	}


	Matrix3x3 GraphicsManager::CalculateTransformationMatrix(Vector2D position, Vector2D scale, float rotation)
	{
		// Calculate World Position to account for origin at top left
		Vector2D worldPosition = Vector2D
		(
			position.x - (Window::GLFWApplication::windowWidth / 2.0f),
			(Window::GLFWApplication::windowHeight / 2.0f) - position.y
		);

		//// Using GLM Lib
		//// Model matrix
		//glm::mat4 modelMatrix(1.0f);
		//
		//// Translation
		//glm::vec3 translateMatrix{ worldPosition.x, worldPosition.y, 0.0f };
		//
		//// Scaling
		//glm::vec3 scaleMatrix{ scale.x , scale.y, 1.0f };
		//
		//// Rotation
		//GLfloat rotationAngle = rotation;
		//
		//// Apply transformations
		//modelMatrix = glm::translate(modelMatrix, translateMatrix); // Translation
		//modelMatrix = glm::rotate(modelMatrix, glm::radians(rotationAngle), glm::vec3(0.0f, 0.0f, 1.0f)); // Rotation (0 degrees)
		//modelMatrix = glm::scale(modelMatrix, scaleMatrix); // Scaling
		//
		//// Set up world to NDC matrix
		//glm::mat4 world_to_NDC_matrix(1.0f);
		//glm::vec3 world_scaling_matrix{ 2.0f / Window::GLFWApplication::windowWidth, 2.0f / Window::GLFWApplication::windowHeight, 1.0f };
		//world_to_NDC_matrix = glm::scale(world_to_NDC_matrix, world_scaling_matrix);
		//
		//// Combine transformations (model to NDC)
		//glm::mat4 model_to_NDC_matrix(1.0f);
		//model_to_NDC_matrix = world_to_NDC_matrix * modelMatrix;
		// 
		// Convert to 3x3 matrix for further operations (for 2D transformations)
		//Matrix modelToDisplayTransform({
		//	model_to_NDC_matrix[0][0], model_to_NDC_matrix[0][1], 0.0f,
		//	model_to_NDC_matrix[1][0], model_to_NDC_matrix[1][1], 0.0f,
		//	model_to_NDC_matrix[3][0], model_to_NDC_matrix[3][1], 1.0f });

		// Using Matrix3x3 Lib
		// Create translation matrix
		Matrix3x3 translateMatrix;
		CreateTranslationMatrix(translateMatrix, worldPosition.x, worldPosition.y);

		// Create rotation matrix
		Matrix3x3 rotationMatrix;
		CreateDegreeRotationMatrix(rotationMatrix, rotation);

		// Create scaling matrix
		Matrix3x3 scaleMatrix;
		CreateScalingMatrix(scaleMatrix, scale.x, scale.y);

		// Apply transformations
		Matrix3x3 modelMatrix = translateMatrix * rotationMatrix * scaleMatrix;

		// Set up world to NDC matrix
		Matrix3x3 world_to_NDC_matrix;
		CreateScalingMatrix(world_to_NDC_matrix, 
			2.0f / Window::GLFWApplication::windowWidth, 
			2.0f / Window::GLFWApplication::windowHeight);

		// Apply transformations
		Matrix3x3 model_to_NDC_matrix = world_to_NDC_matrix * modelMatrix;
		
		return model_to_NDC_matrix;
	}


	void Engine::GraphicsManager::DrawTexture(std::vector<glm::mat3> const& transformMatrix, std::string model, Shader& componentShader)
	{
		// Get the Shader and use the shader program if it is not the same
		//auto& shaderProgramContainer = Engine::AssetManager::GetAllShaders();
		//Shader& componentShader = assetManager_.GetShader("texture");
		if (currentShader != componentShader.GetProgramHandle())
		{
			componentShader.UseShaderProgram();
			currentShader = componentShader.GetProgramHandle();
		}
		// Get the model and bind the VAO
		Model& componentModel = models_[model];
		glBindVertexArray(componentModel.vaoID_);

		// Set uniform value
		// Cache uniform location if not already cached
		static GLint uniformVariableLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uTex2d");
		if (uniformVariableLocation < 0)
		{
			Window::Console::Log("Uniform variable doesn't exist!!!");
			std::exit(EXIT_FAILURE);
		}

		// Check if the texture unit has changed
		static GLint lastTextureUnit = -1;
		if (lastTextureUnit != static_cast<GLint>(componentModel.textureUnit_))
		{
			// Set the uniform value only if it has changed
			glUniform1i(uniformVariableLocation, static_cast<GLint>(componentModel.textureUnit_));
			lastTextureUnit = static_cast<GLint>(componentModel.textureUnit_);

			// Set texture and render
			glActiveTexture(GL_TEXTURE0 + componentModel.textureUnit_);
			glBindTexture(GL_TEXTURE_2D, componentModel.textureID_);
		}

		// The instance VBO
		GLuint instanceVBO;
		glGenBuffers(1, &instanceVBO);
		glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);

		// Create storage for VBO
		glNamedBufferStorage
		(
			instanceVBO,
			transformMatrix.size() * sizeof(glm::mat3),
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			instanceVBO,
			0,
			transformMatrix.size() * sizeof(glm::mat3),
			transformMatrix.data()
		);
		glBindVertexArray(componentModel.vaoID_);


		// Step 2: Setup instancing attributes for transformation matrix
		// Each matrix will take up 3 attributes (since it's a 3x3 matrix)
		GLsizei vec3Size = sizeof(glm::vec3);
		for (int i = 0; i < 3; ++i)
		{
			glEnableVertexAttribArray(2 + i); // Assuming you have 3 pre-existing attributes (e.g., position, texture coordinates, etc.)
			glVertexAttribPointer(2 + i, 3, GL_FLOAT, GL_FALSE, vec3Size * 3, (void*)(uintptr_t)(i * vec3Size));
			glVertexAttribDivisor(2 + i, 1); // Set attribute divisor for instancing
		}
		// Step 3: Perform instanced draw call
		glDrawElementsInstanced
		(
			componentModel.primitiveType_,
			componentModel.drawElementCount_,
			GL_UNSIGNED_SHORT,
			NULL,
			static_cast<GLsizei>(transformMatrix.size())
		);
		glDeleteBuffers(1, &instanceVBO);
	}


	void Engine::GraphicsManager::DrawColor(glm::mat3 const& transformMatrix, std::string drawShape, Color4D const& color, Shader& componentShader)
	{
		// std::unordered_map<std::string, Shader>& shaderProgramContainer = Engine::AssetManager::GetAllShaders();
		// Shader& componentShader = assetManager_.GetShader("color");
		if (currentShader != componentShader.GetProgramHandle())
		{
			componentShader.UseShaderProgram();
			currentShader = componentShader.GetProgramHandle();
		}

		Model& componentModel = models_[drawShape];
		glBindVertexArray(componentModel.vaoID_);

		static GLint colorModelUniformLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uModel_to_NDC");
		if (colorModelUniformLocation >= 0)
		{
			glUniformMatrix3fv
			(
				colorModelUniformLocation,
				1,
				GL_FALSE,
				glm::value_ptr(transformMatrix)
			);
		}
		else
		{
			Window::Console::Log("Uniform variable doesn't exist!!!");
			std::exit(EXIT_FAILURE);
		}

		componentShader.SetShaderUniform("uColor", color);
		switch (componentModel.primitiveType_)
		{
		case GL_POINTS:
			glPointSize(5.f);
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			glPointSize(1.f);
			break;

		case GL_LINES:
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			break;

		case GL_TRIANGLE_FAN:
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			break;

		case GL_TRIANGLE_STRIP:
			glDrawElements(componentModel.primitiveType_, componentModel.drawElementCount_, GL_UNSIGNED_SHORT, NULL);
			break;
		}
	}


	void Engine::GraphicsManager::DebugDrawLine(Shader& componentShader, Vector2D startPos, Vector2D endPos, float lineWidth, PresetColor presetcolor)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glLineWidth(lineWidth);

		Vector2D direction = endPos - startPos;
		Vector2D scale{};
		scale.Set(ComputeLength(direction), lineWidth);
		float rotation = -1.0f * atan2f(direction.y, direction.x) * (180.0f / PI);
		Vector2D position = startPos + direction * 0.5f;
		Matrix3x3 transform = CalculateTransformationMatrix(position, scale, rotation);
		
		Color4D color4d(presetcolor);
		color4d.alpha = 0.5f;

		DrawColor(transform, "line", color4d, componentShader);

		glDisable(GL_BLEND);
	}


	void Engine::GraphicsManager::DebugDrawCircle(Shader& componentShader, Vector2D pos, float radius, PresetColor presetcolor)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		Color4D color4d(presetcolor);
		color4d.alpha = 0.5f;

		Vector2D scale{ radius, radius };
		float rotation = 0.0f;
		Vector2D position = pos;
		Matrix3x3 transform = CalculateTransformationMatrix(position, scale, rotation);

		DrawColor(transform, "circle", color4d, componentShader);

		glDisable(GL_BLEND);
	}


	void Engine::GraphicsManager::DebugDrawDot(Shader& componentShader, Vector2D pos, float dotScale, PresetColor presetcolor)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		Color4D color4d(presetcolor);
		color4d.alpha = 0.5f;

		Vector2D scale{ dotScale, dotScale };
		float rotation = 0;
		Vector2D position = pos;
		Matrix3x3 transform = CalculateTransformationMatrix(position, scale, rotation);

		DrawColor(transform, "dot", color4d, componentShader);

		glDisable(GL_BLEND);
	}


	void Engine::GraphicsManager::DebugDrawSquare(Shader& componentShader, Vector2D pos, Vector2D size, float rotation, PresetColor presetcolor)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		Color4D color4d(presetcolor);
		color4d.alpha = 0.5f;

		Matrix3x3 transform = CalculateTransformationMatrix(pos, size, rotation);
		DrawColor(transform, "square", color4d, componentShader);

		glDisable(GL_BLEND);
	}


	void Engine::GraphicsManager::ClearRender()
	{
		currentShader = std::numeric_limits<GLuint>::max();
	}


	void Engine::GraphicsManager::ClearInstanceTransform()
	{
		instanceTransformMatrix.clear();
		instanceTransformMatrix.reserve(16);
	}

	void GraphicsManager::Clear()
	{
		models_.clear();
		currentShader = std::numeric_limits<GLuint>::max();
		renderLayer.clear();
		renderOrder.clear();
		instanceTransformMatrix.clear();
		renderOrderNames.clear();
	}
}