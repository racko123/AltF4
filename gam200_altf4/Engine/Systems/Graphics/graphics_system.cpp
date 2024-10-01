/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		graphics_system.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the Graphics System. This system will
			handle the rendering of texture.
@log		18/09/2024 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "graphics_system.hpp"

//===================//
//  DEFINITION
//===================//
namespace Engine
{
	std::unordered_map<std::string, Engine::GraphicsSystem::Model> Engine::GraphicsSystem::models_;
	std::unordered_map<std::string, Engine::Shader> Engine::GraphicsSystem::shaderProgramContainer_;
	bool Engine::GraphicsSystem::debugDraw{ false };
}

namespace Engine 
{

	void Engine::GraphicsSystem::Initialise()
	{
		COMPONENT_MANAGER.RegisterComponent<Engine::TextureComponent>("TextureComponent");
		COMPONENT_MANAGER.RegisterComponent<Engine::ColorComponent>("ColorComponent");
		COMPONENT_MANAGER.RegisterComponent<Engine::DebugDrawComponent>("DebugDrawComponent");
		SetDebugEvent();
		Engine::LoadTexture();
		InitialiseShaderProgram();
		InitialiseModel();
		SetBackgroundColor(0.0f, 0.0f, 0.0f, 0.0f);
		glViewport(0, 0, Window::GLFWApplication::windowWidth, Window::GLFWApplication::windowHeight);
	}



	void Engine::GraphicsSystem::Update()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		// For transparency of image 
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		COMPONENT_MANAGER.UpdateComponents<Engine::TextureComponent, Engine::TransformComponent>(UpdateTextureComponent);
		COMPONENT_MANAGER.UpdateComponents<Engine::ColorComponent, Engine::TransformComponent>(UpdateColorComponent);
		if (debugDraw)
		{
			COMPONENT_MANAGER.UpdateComponents<Engine::TransformComponent, Engine::DebugDrawComponent>(UpdateDebugDrawComponentWithTransform);
			COMPONENT_MANAGER.UpdateComponents<Engine::DebugDrawComponent>(UpdateDebugDrawComponent);
		}
		// Clean up
		glDisable(GL_BLEND);
	}


	void Engine::GraphicsSystem::InitialiseModel()
	{
		GLuint textureUnit = 1;
		for (const auto& [texture_name, textureID] : textureImageMap)
		{
			InitialiseTextureModel(texture_name, textureUnit, textureID);
			++textureUnit;
		}
		InitialiseColorModel();
	}


	void Engine::GraphicsSystem::InitialiseTextureModel(std::string textureName, GLuint textureUnit, GLuint textureID)
	{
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


	void Engine::GraphicsSystem::InitialiseColorModel()
	{
		InitialiseColorSquare();
		InitialiseColorDot();
		InitialiseColorCircle();
	}


	void Engine::GraphicsSystem::InitialiseColorSquare()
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

		model.textureUnit_ = 0;
		models_["square"] = model;
		models_["line"] = model;
	}


	void Engine::GraphicsSystem::InitialiseColorDot()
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


	void Engine::GraphicsSystem::InitialiseColorCircle()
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


	void Engine::GraphicsSystem::InitialiseShaderProgram()
	{
		// Get shader folder
		std::string imagePath = std::filesystem::current_path().string() + "/Assets/Shaders";

		// For each file in the folder
		for (const auto& entry : std::filesystem::directory_iterator(imagePath))
		{
			// Full file path 
			std::string filePath = entry.path().string();
			// Extract the filename without extension
			std::string fileName = entry.path().stem().string();
			// Find shader source file for color
			if (fileName.find("color") != std::string::npos)
			{
				if (shaderProgramContainer_.find("color") == shaderProgramContainer_.end())
				{
					std::string filePathExtension = imagePath + "/" + fileName;
					std::string vertexSourceFile = filePathExtension + ".vert";
					std::string fragmentSourceFile = filePathExtension + ".frag";
					shaderProgramContainer_["color"] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
				}
			}
			// Find shader source file for texture
			else if (fileName.find("texture") != std::string::npos)
			{
				if (shaderProgramContainer_.find("texture") == shaderProgramContainer_.end())
				{
					std::string filePathExtension = imagePath + "/" + fileName;
					std::string vertexSourceFile = filePathExtension + ".vert";
					std::string fragmentSourceFile = filePathExtension + ".frag";
					shaderProgramContainer_["texture"] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
				}
			}
		}
	}


	void Engine::GraphicsSystem::UpdateTextureComponent(Engine::TextureComponent& textureComponent, Engine::TransformComponent& transformComponent)
	{

		glm::mat3 modelToDisplayTransform = CalculateTransformationMatrix(transformComponent);

		Shader& componentShader = shaderProgramContainer_[textureComponent.GetShaderRef()];
		componentShader.UseShaderProgram();

		Model& componentModel = models_[textureComponent.GetModelRef()];
		glBindVertexArray(componentModel.vaoID_);

		static GLint modelTextureUniformLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uModel_to_NDC");
		if (modelTextureUniformLocation < 0)
		{
			std::cout << "Uniform variable doesn't exist!!!\n";
			std::exit(EXIT_FAILURE);
		}
		glUniformMatrix3fv(modelTextureUniformLocation, 1, GL_FALSE, glm::value_ptr(modelToDisplayTransform));



		// Set uniform value
		// Cache uniform location if not already cached
		static GLint uniformVariableLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uTex2d");
		if (uniformVariableLocation < 0)
		{
			std::cout << "Uniform variable doesn't exist!!!\n";
			std::exit(EXIT_FAILURE);
		}

		// Check if the texture unit has changed
		static GLint lastTextureUnit = -1;
		if (lastTextureUnit != static_cast<GLint>(componentModel.textureUnit_))
		{
			// Set the uniform value only if it has changed
			glUniform1i(uniformVariableLocation, static_cast<GLint>(componentModel.textureUnit_));
			lastTextureUnit = static_cast<GLint>(componentModel.textureUnit_);
		}
		
		// Set texture and render
		glActiveTexture(GL_TEXTURE0 + componentModel.textureUnit_);
		glBindTexture(GL_TEXTURE_2D, componentModel.textureID_);
		glDrawElements(componentModel.primitiveType_, componentModel.drawElementCount_, GL_UNSIGNED_SHORT, NULL);


	}


	void Engine::GraphicsSystem::UpdateColorComponent(Engine::ColorComponent& colorComponent, Engine::TransformComponent& transformComponent)
	{
		glm::mat3 modelToDisplayTransform = CalculateTransformationMatrix(transformComponent);
		
		Shader& componentShader = shaderProgramContainer_[colorComponent.GetShaderRef()];
		componentShader.UseShaderProgram();

		Model& componentModel = models_[colorComponent.GetModelRef()];
		glBindVertexArray(componentModel.vaoID_);

		static GLint colorModelUniformLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uModel_to_NDC");
		if (colorModelUniformLocation >= 0)
		{
			glUniformMatrix3fv
			(
				colorModelUniformLocation,
				1,
				GL_FALSE,
				glm::value_ptr(modelToDisplayTransform)
			);
		}
		else
		{
			std::cout << "Uniform variable doesn't exist!!!\n";
			std::exit(EXIT_FAILURE);
		}

		componentShader.SetShaderUniform("uColor", colorComponent.GetColor());
		switch (componentModel.primitiveType_)
		{
		case GL_POINTS:
			glPointSize(5.f);
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			glPointSize(1.f);	
			break;

		case GL_TRIANGLE_FAN:
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			break;
			
		case GL_TRIANGLE_STRIP:
			glDrawElements(componentModel.primitiveType_, componentModel.drawElementCount_, GL_UNSIGNED_SHORT, NULL);
			break;
		}
	}

	void GraphicsSystem::UpdateDebugDrawComponent(DebugDrawComponent& debugDrawComponent)
	{
		glm::mat3 modelToDisplayTransform = CalculateTransformationMatrix(debugDrawComponent);

		Shader& componentShader = shaderProgramContainer_[debugDrawComponent.GetShaderRef()];
		componentShader.UseShaderProgram();

		Model& componentModel = models_[debugDrawComponent.GetModelRef()];
		glBindVertexArray(componentModel.vaoID_);

		static GLint colorModelUniformLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uModel_to_NDC");
		if (colorModelUniformLocation >= 0)
		{
			glUniformMatrix3fv
			(
				colorModelUniformLocation,
				1,
				GL_FALSE,
				glm::value_ptr(modelToDisplayTransform)
			);
		}
		else
		{
			std::cout << "Uniform variable doesn't exist!!!\n";
			std::exit(EXIT_FAILURE);
		}

		componentShader.SetShaderUniform("uColor", debugDrawComponent.GetColor());
		switch (componentModel.primitiveType_)
		{
		case GL_POINTS:
			glPointSize(5.f);
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			glPointSize(1.f);
			break;

		case GL_TRIANGLE_FAN:
			glDrawArrays(componentModel.primitiveType_, 0, componentModel.drawElementCount_);
			break;

		case GL_TRIANGLE_STRIP:
			glDrawElements(componentModel.primitiveType_, componentModel.drawElementCount_, GL_UNSIGNED_SHORT, NULL);
			break;
		}
	}

	void GraphicsSystem::UpdateDebugDrawComponentWithTransform
	(TransformComponent& transformComponent, DebugDrawComponent& debugDrawComponent)
	{
		debugDrawComponent.position = transformComponent.position;
		debugDrawComponent.scale = transformComponent.scale;
		debugDrawComponent.rotation = transformComponent.rotation;
	}


	glm::mat3 GraphicsSystem::CalculateTransformationMatrix(Engine::TransformComponent& transformComponent)
	{
		// Calculate NDC position
		glm::vec2 modelPosition = { transformComponent.position.x, transformComponent.position.y };
		// Calculate World Position to account for origin at top left
		glm::vec2 worldPosition = glm::vec2
		(
			modelPosition.x - (Window::GLFWApplication::windowWidth / 2.0f),
			(Window::GLFWApplication::windowHeight / 2.0f) - modelPosition.y
		);

		// Get scale
		glm::vec2 scale = { transformComponent.scale.x, transformComponent.scale.y };
		// Get rotation
		float rotation = transformComponent.rotation;

		// Model matrix
		glm::mat4 modelMatrix(1.0f);

		// Translation
		glm::vec3 translateMatrix{ worldPosition.x, worldPosition.y, 0.0f };

		// Scaling
		glm::vec3 scaleMatrix{ scale.x , scale.y, 1.0f };

		// Rotation
		GLfloat rotationAngle = rotation;

		// Apply transformations
		modelMatrix = glm::translate(modelMatrix, translateMatrix); // Translation
		modelMatrix = glm::rotate(modelMatrix, glm::radians(rotationAngle), glm::vec3(0.0f, 0.0f, 1.0f)); // Rotation (0 degrees)
		modelMatrix = glm::scale(modelMatrix, scaleMatrix); // Scaling

		// Set up world to NDC matrix
		glm::mat4 world_to_NDC_matrix(1.0f);
		glm::vec3 world_scaling_matrix{ 2.0f / Window::GLFWApplication::windowWidth, 2.0f / Window::GLFWApplication::windowHeight, 1.0f };
		world_to_NDC_matrix = glm::scale(world_to_NDC_matrix, world_scaling_matrix);

		// Combine transformations (model to NDC)
		glm::mat4 model_to_NDC_matrix(1.0f);
		model_to_NDC_matrix = world_to_NDC_matrix * modelMatrix;

		// Convert to 3x3 matrix for further operations (for 2D transformations)
		glm::mat3 modelToDisplayTransform = glm::mat3
		(
			model_to_NDC_matrix[0][0], model_to_NDC_matrix[0][1], 0,
			model_to_NDC_matrix[1][0], model_to_NDC_matrix[1][1], 0,
			model_to_NDC_matrix[3][0], model_to_NDC_matrix[3][1], 1.0f
		);

		return modelToDisplayTransform;
	}


	glm::mat3 GraphicsSystem::CalculateTransformationMatrix(Engine::DebugDrawComponent& debugDrawComponent)
	{

		// Calculate World Position to account for origin at top left
		glm::vec2 worldPosition = glm::vec2
		(
			debugDrawComponent.position.x - (Window::GLFWApplication::windowWidth / 2.0f),
			(Window::GLFWApplication::windowHeight / 2.0f) - debugDrawComponent.position.y
		);

		// Model matrix
		glm::mat4 modelMatrix(1.0f);

		// Translation
		glm::vec3 translateMatrix{ worldPosition.x, worldPosition.y, 0.0f };

		// Scaling
		glm::vec3 scaleMatrix{ debugDrawComponent.scale.x , debugDrawComponent.scale.y, 1.0f };

		// Rotation
		GLfloat rotationAngle = debugDrawComponent.rotation;

		// Apply transformations
		modelMatrix = glm::translate(modelMatrix, translateMatrix); // Translation
		modelMatrix = glm::rotate(modelMatrix, glm::radians(rotationAngle), glm::vec3(0.0f, 0.0f, 1.0f)); // Rotation (0 degrees)
		modelMatrix = glm::scale(modelMatrix, scaleMatrix); // Scaling

		// Set up world to NDC matrix
		glm::mat4 world_to_NDC_matrix(1.0f);
		glm::vec3 world_scaling_matrix{ 2.0f / Window::GLFWApplication::windowWidth, 2.0f / Window::GLFWApplication::windowHeight, 1.0f };
		world_to_NDC_matrix = glm::scale(world_to_NDC_matrix, world_scaling_matrix);

		// Combine transformations (model to NDC)
		glm::mat4 model_to_NDC_matrix(1.0f);
		model_to_NDC_matrix = world_to_NDC_matrix * modelMatrix;

		// Convert to 3x3 matrix for further operations (for 2D transformations)
		glm::mat3 modelToDisplayTransform = glm::mat3
		(
			model_to_NDC_matrix[0][0], model_to_NDC_matrix[0][1], 0,
			model_to_NDC_matrix[1][0], model_to_NDC_matrix[1][1], 0,
			model_to_NDC_matrix[3][0], model_to_NDC_matrix[3][1], 1.0f
		);

		return modelToDisplayTransform;
	}

	void Engine::GraphicsSystem::SetDebugEvent()
	{
		Engine::EventCallbackIdentifier id = services_.GetEventManager().RegisterCallback(
			[](Engine::EventContext const&)
			{
				GraphicsSystem::debugDraw = !GraphicsSystem::debugDraw;

				if (GraphicsSystem::debugDraw == true)
				{
					std::cout << "Debug Draw Mode is enabled" << std::endl;
				}
				else
				{
					std::cout << "Debug Draw Mode is disabled" << std::endl;
				}
			});

		services_.GetEventManager().Subscribe<Engine::EventType::SetDebugDraw>(id);
	}


}






