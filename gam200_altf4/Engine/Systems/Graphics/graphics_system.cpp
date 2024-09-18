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

// add std::array to pch
#include <array>
#include "graphics_system.hpp"
#include "renderer.hpp"
#include "texture_loader.hpp"

//===================//
//  DEFINITION
//===================//

void Graphics::GraphicsSystem::Initialise()
{
	Graphics::LoadTexture();


	std::string test = std::filesystem::current_path().string() + "\\Assets\\Shaders\\shader_texture_vertex.vert";
	std::string test1 = std::filesystem::current_path().string() + "\\Assets\\Shaders\\shader_texture_fragment.frag";


	//std::string image_path = std::filesystem::current_path().string() + "/Assets/Shaders";
	//for (const auto& entry : std::filesystem::directory_iterator(image_path))
	//{
	//	// Full file path 
	//	std::string filePath = entry.path().string();
	//	// Extract the filename without extension
	//	std::string fileName = entry.path().stem().string();
	//	std::ifstream input(filePath);
	//}

	std::vector<ShaderSourceFiles> shaderSourceFile
	{
		std::make_pair(test, test1),
		std::make_pair("Shader/shader_color_vertex.vert", "Shader/shader_color_fragment.frag")
	};
	InitialiseShaderProgram(shaderSourceFile);



	InitialiseModel();
	SetBackgroundColor(1.0f, 0.0f, 0.0f, 0.0f);
}

void Graphics::GraphicsSystem::Update()
{
	glClear(GL_COLOR_BUFFER_BIT);
}


void Graphics::GraphicsSystem::InitialiseModel()
{
	GLuint texture_unit = 1;
	for (const auto& [texture_name, textureID] : textureImageMap)
	{
		InitialiseTextureModel(texture_name, texture_unit, textureID);
		++texture_unit;
	}
	InitialiseColorModel();
}


void Graphics::GraphicsSystem::InitialiseTextureModel(std::string texture_name, GLuint texture_unit, GLuint textureID)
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
	model.shd_ref = 0;

	models_[texture_name] = model;
}


void Graphics::GraphicsSystem::InitialiseColorModel()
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

	model.shd_ref = 1; // Assuming you have a different shader program for color models

	model.texture_unit = 0;
	models_["Color"] = model;
}


