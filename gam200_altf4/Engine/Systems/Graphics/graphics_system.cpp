/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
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
	std::unordered_map<std::string, Engine::Shader> Engine::GraphicsSystem::shaderProgramContainer;
}

namespace Engine 
{

	void Engine::GraphicsSystem::Initialise()
	{
		componentManager_.RegisterComponent<Engine::TextureComponent>("TextureComponent");
		componentManager_.RegisterComponent<Engine::TransformComponent>("TransformComponent");
		componentManager_.RegisterComponent<Engine::ColorComponent>("ColorComponent");
		Engine::LoadTexture();
		InitialiseShaderProgram();
		InitialiseModel();
		SetBackgroundColor(1.0f, 1.0f, 1.0f, 1.0f);
		glViewport(0, 0, 800, 600);
	}

	void Engine::GraphicsSystem::Update()
	{
		glClear(GL_COLOR_BUFFER_BIT);
		componentManager_.UpdateComponents<Engine::TextureComponent, Engine::TransformComponent>(UpdateTextureComponent);
		componentManager_.UpdateComponents<Engine::ColorComponent, Engine::TransformComponent>(UpdateColorComponent);
	}


	void Engine::GraphicsSystem::InitialiseModel()
	{
		GLuint texture_unit = 1;
		for (const auto& [texture_name, textureID] : textureImageMap)
		{
			InitialiseTextureModel(texture_name, texture_unit, textureID);
			++texture_unit;
		}
		InitialiseColorModel();
	}


	void Engine::GraphicsSystem::InitialiseTextureModel(std::string texture_name, GLuint texture_unit, GLuint textureID)
	{
		// vertex position attributes
		std::array<glm::vec2, 4> pos_vtx
		{
			glm::vec2(0.5f, -0.5f),				// btm right	0
			glm::vec2(0.5f, 0.5f),				// top right	1
			glm::vec2(-0.5f, 0.5f),				// top left		2
			glm::vec2(-0.5f, -0.5f)				// btm left		3
		};


		// texture coordinate attributes
		std::array<glm::vec2, 4> tex_vtx
		{
			glm::vec2(1.0f, 0.0f),				// btm right
			glm::vec2(1.0f, 1.0f),				// top right
			glm::vec2(0.0f, 1.0f),				// top left	
			glm::vec2(0.0f, 0.0f)				// btm left	
		};

		// Need indices for triangle strip
		std::vector<GLushort> indices{ 2, 3, 1, 0 };

		// Set up the VBO (vertex buffer object)
		GLsizei position_data_offset = 0;
		GLsizei position_attribute_size = sizeof(glm::vec2);
		GLsizei position_data_size = position_attribute_size * static_cast<GLsizei>(pos_vtx.size());

		GLsizei texture_data_offset = position_data_size;
		GLsizei texture_attribute_size = sizeof(glm::vec2);
		GLsizei texture_data_size = texture_attribute_size * static_cast<GLsizei>(tex_vtx.size());

		// VBO handle
		GLuint vbo_hdl;
		glCreateBuffers(1, &vbo_hdl);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vbo_hdl, 
			position_data_size + texture_data_size,
			nullptr, 
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vbo_hdl,
			position_data_offset,
			position_data_size,
			pos_vtx.data()
		);

		// Texture Coordinate data
		glNamedBufferSubData
		(
			vbo_hdl,
			texture_data_offset,
			texture_data_size,
			tex_vtx.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO, EBO and VBO
		glCreateVertexArrays(1, &model.vaoid);
		glEnableVertexArrayAttrib(model.vaoid, 0);
		glVertexArrayVertexBuffer(model.vaoid, 0, vbo_hdl, position_data_offset, position_attribute_size);
		glVertexArrayAttribFormat(model.vaoid, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoid, 0, 0);

		glEnableVertexArrayAttrib(model.vaoid, 1);
		glVertexArrayVertexBuffer(model.vaoid, 1, vbo_hdl, texture_data_offset, texture_attribute_size);
		glVertexArrayAttribFormat(model.vaoid, 1, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoid, 1, 1);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitive_type = GL_TRIANGLE_STRIP;
		model.draw_cnt = static_cast<GLuint>(indices.size());			// number of vertices
		model.primitive_cnt = 2;										// number of primitives

		// EBO is needed as it is indexed based 
		GLuint ebo_hdl;
		glCreateBuffers(1, &ebo_hdl);
		glNamedBufferStorage
		(
			ebo_hdl,
			sizeof(GLushort) * model.draw_cnt,
			reinterpret_cast<GLvoid*>(indices.data()),
			GL_DYNAMIC_STORAGE_BIT
		);

		glVertexArrayElementBuffer(model.vaoid, ebo_hdl);
		glBindVertexArray(0);

		model.texture_ID = textureID;
		model.texture_unit = texture_unit;
		glBindTextureUnit(texture_unit, textureID);

		models_[texture_name] = model;
	}


	void Engine::GraphicsSystem::InitialiseColorModel()
	{
			// Vertex position attributes
		std::array<glm::vec2, 4> pos_vtx
		{
			glm::vec2(0.5f, -0.5f),                // btm right  0
			glm::vec2(0.5f, 0.5f),                 // top right  1
			glm::vec2(-0.5f, 0.5f),                // top left   2
			glm::vec2(-0.5f, -0.5f)                // btm left   3
		};

		// Need indices for triangle strip
		std::vector<GLushort> indices{ 2, 3, 1, 0 };

		// Set up the VBO (vertex buffer object)
		GLsizei position_data_offset = 0;
		GLsizei position_attribute_size = sizeof(glm::vec2);
		GLsizei position_data_size = position_attribute_size * static_cast<GLsizei>(pos_vtx.size());

		// VBO handle
		GLuint vbo_hdl;
		glCreateBuffers(1, &vbo_hdl);
		// Create storage for VBO
		glNamedBufferStorage
		(
			vbo_hdl,
			position_data_size,
			nullptr,
			GL_DYNAMIC_STORAGE_BIT
		);

		// Position data
		glNamedBufferSubData
		(
			vbo_hdl,
			position_data_offset,
			position_data_size,
			pos_vtx.data()
		);

		// Set up the model model
		Model model{};

		// Set up the VAO and VBO
		glCreateVertexArrays(1, &model.vaoid);
		glEnableVertexArrayAttrib(model.vaoid, 0);
		glVertexArrayVertexBuffer(model.vaoid, 0, vbo_hdl, position_data_offset, position_attribute_size);
		glVertexArrayAttribFormat(model.vaoid, 0, 2, GL_FLOAT, GL_FALSE, 0);
		glVertexArrayAttribBinding(model.vaoid, 0, 0);
		glBindVertexArray(0);

		// Set the data member of model
		model.primitive_type = GL_TRIANGLE_STRIP;
		model.draw_cnt = static_cast<GLuint>(indices.size());           // number of vertices
		model.primitive_cnt = 2;                                       // number of primitives

		// EBO is needed as it is indexed based
		GLuint ebo_hdl;
		glCreateBuffers(1, &ebo_hdl);
		glNamedBufferStorage
		(
			ebo_hdl,
			sizeof(GLushort)* model.draw_cnt,
			reinterpret_cast<GLvoid*>(indices.data()),
			GL_DYNAMIC_STORAGE_BIT
		);

		glVertexArrayElementBuffer(model.vaoid, ebo_hdl);
		glBindVertexArray(0);

		model.texture_unit = 0;
		models_["color"] = model;
	}


	void Engine::GraphicsSystem::InitialiseShaderProgram()
	{
		std::string imagePath = std::filesystem::current_path().string() + "/Assets/Shaders";
		for (const auto& entry : std::filesystem::directory_iterator(imagePath))
		{
			// Full file path 
			std::string filePath = entry.path().string();
			// Extract the filename without extension
			std::string fileName = entry.path().stem().string();
			if (fileName.find("color") != std::string::npos)
			{
				if (shaderProgramContainer.find("color") == shaderProgramContainer.end())
				{
					std::string filePathExtension = imagePath + "/" + fileName;
					std::string vertexSourceFile = filePathExtension + ".vert";
					std::string fragmentSourceFile = filePathExtension + ".frag";
					shaderProgramContainer["color"] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
				}
			}
			else if (fileName.find("texture") != std::string::npos)
			{
				if (shaderProgramContainer.find("texture") == shaderProgramContainer.end())
				{
					std::string filePathExtension = imagePath + "/" + fileName;
					std::string vertexSourceFile = filePathExtension + ".vert";
					std::string fragmentSourceFile = filePathExtension + ".frag";
					shaderProgramContainer["texture"] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
				}
			}
		}
	}



	void Engine::GraphicsSystem::UpdateTextureComponent(Engine::TextureComponent& textureComponent, Engine::TransformComponent& transformComponent)
	{

		glm::mat3 mdl_to_ndc_xform = CalculateTransformation(transformComponent);

		Shader& componentShader = shaderProgramContainer[textureComponent.shaderRef_];
		componentShader.UseShaderProgram();

		Model& componentModel = models_[textureComponent.modelRef_];
		glBindVertexArray(componentModel.vaoid);

		GLint uniformVariableLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uModel_to_NDC");
		if (uniformVariableLocation >= 0) 
		{
			glUniformMatrix3fv
			(
				uniformVariableLocation, 
				1, 
				GL_FALSE, 
				glm::value_ptr(mdl_to_ndc_xform)
			);
		}
		else 
		{
			std::cout << "Uniform variable doesn't exist!!!\n";
			std::exit(EXIT_FAILURE);
		}

		componentShader.SetShaderUniform("uTex2d", static_cast<GLint>(componentModel.texture_unit));
		glActiveTexture(GL_TEXTURE0 + componentModel.texture_unit);
		glBindTexture(GL_TEXTURE_2D, componentModel.texture_ID);
		glDrawElements(componentModel.primitive_type, componentModel.draw_cnt, GL_UNSIGNED_SHORT, NULL);

		glBindVertexArray(0);
		glUseProgram(0);
	}


	void Engine::GraphicsSystem::UpdateColorComponent(Engine::ColorComponent& colorComponent, Engine::TransformComponent& transformComponent)
	{
		glm::mat3 mdl_to_ndc_xform = CalculateTransformation(transformComponent);

		Shader& componentShader = shaderProgramContainer[colorComponent.shaderRef_];
		componentShader.UseShaderProgram();

		Model& componentModel = models_[colorComponent.modelRef_];
		glBindVertexArray(componentModel.vaoid);

		GLint uniformVariableLocation = glGetUniformLocation(componentShader.GetProgramHandle(), "uModel_to_NDC");
		if (uniformVariableLocation >= 0)
		{
			glUniformMatrix3fv
			(
				uniformVariableLocation,
				1,
				GL_FALSE,
				glm::value_ptr(mdl_to_ndc_xform)
			);
		}
		else
		{
			std::cout << "Uniform variable doesn't exist!!!\n";
			std::exit(EXIT_FAILURE);
		}

		glEnable(GL_BLEND);
		// Set blend function for transparency (standard alpha blending)
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		componentShader.SetShaderUniform("uColor", colorComponent.color_);
		glDrawElements(componentModel.primitive_type, componentModel.draw_cnt, GL_UNSIGNED_SHORT, NULL);

		glDisable(GL_BLEND);
		glBindVertexArray(0);
		glUseProgram(0);
	}


	glm::mat3 GraphicsSystem::CalculateTransformation(Engine::TransformComponent& transformComponent)
	{
		// Calculate NDC position
		glm::vec2 modelPosition = { transformComponent.GetPosition().GetX(), transformComponent.GetPosition().GetY() };
		// Calculate World Position to account for origin at top left
		glm::vec2 worldPosition = glm::vec2
		(
			modelPosition.x - (800 / 2.0f),
			(600 / 2.0f) - modelPosition.y
		);
		// Get scale
		glm::vec2 scale = { transformComponent.GetScale().GetX(), transformComponent.GetScale().GetY() };
		// Get rotation
		float rotation = transformComponent.GetRotation();

		// Model matrix
		glm::mat4 model_matrix(1.0f);

		// Translation
		glm::vec3 translate_matrix{ worldPosition.x, worldPosition.y, 0.0f };

		// Scaling
		glm::vec3 scale_matrix{ scale.x , scale.y, 1.0f };

		// Rotation
		GLfloat rotation_angle = rotation;

		// Apply transformations
		model_matrix = glm::translate(model_matrix, translate_matrix); // Translation
		model_matrix = glm::rotate(model_matrix, glm::radians(rotation_angle), glm::vec3(0.0f, 0.0f, 1.0f)); // Rotation (0 degrees)
		model_matrix = glm::scale(model_matrix, scale_matrix); // Scaling

		// Set up world to NDC matrix
		glm::mat4 world_to_NDC_matrix(1.0f);
		glm::vec3 world_scaling_matrix{ 2.0f / 800, 2.0f / 600, 1.0f };
		world_to_NDC_matrix = glm::scale(world_to_NDC_matrix, world_scaling_matrix);

		// Combine transformations (model to NDC)
		glm::mat4 model_to_NDC_matrix(1.0f);
		model_to_NDC_matrix = world_to_NDC_matrix * model_matrix;

		// Convert to 3x3 matrix for further operations (for 2D transformations)
		glm::mat3 mdl_to_ndc_xform = glm::mat3
		(
			model_to_NDC_matrix[0][0], model_to_NDC_matrix[1][0], 0,
			model_to_NDC_matrix[0][1], model_to_NDC_matrix[1][1], 0,
			model_to_NDC_matrix[3][0], model_to_NDC_matrix[3][1], 1.0f
		);

		return mdl_to_ndc_xform;
	}

}

