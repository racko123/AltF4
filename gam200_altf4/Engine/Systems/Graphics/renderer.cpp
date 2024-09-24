/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		renderer.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the Renderer. This will
			contain the various functions for rendering.
@log		18/09/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "renderer.hpp"


//===================//
//  DEFINITION
//===================//

namespace Engine
{

	void SetBackgroundColor(float r, float g, float b, float a)
	{
		glClearColor(r, g, b, a);
	}


	void SetBackgroundColor(int r, int g, int b, int a)
	{
		glClearColor( r / 255.f, g / 255.f, b / 255.f, a / 255.f );
	}

	Shader CreateShaderProgram(ShaderSourceFiles const& files)
	{
		Shader shaderProgram;

		// Compile the vertex shader
		if (!shaderProgram.CompileShaderFromFile(GL_VERTEX_SHADER, files.first)) 
		{
			std::cout << "Vertex shader failed to compile: ";
			std::cout << shaderProgram.PrintErrorMessage() << std::endl;
			std::exit(EXIT_FAILURE);
		}

		// Compile the fragment shader
		if (!shaderProgram.CompileShaderFromFile(GL_FRAGMENT_SHADER, files.second)) 
		{
			std::cout << "Fragment shader failed to compile: ";
			std::cout << shaderProgram.PrintErrorMessage() << std::endl;
			std::exit(EXIT_FAILURE);
		}

		// Link the shader program
		if (!shaderProgram.LinkShaderProgram())
		{
			std::cout << "Shader program failed to link!" << std::endl;
			std::exit(EXIT_FAILURE);
		}

		// Validate the shader program
		if (!shaderProgram.ValidateShaderProgram())
		{
			std::cout << "Shader program failed to validate!" << std::endl;
			std::exit(EXIT_FAILURE);
		}

		return shaderProgram;
	}


	std::string Shader::PrintErrorMessage()
	{
		return errorMessage_;
	}


	GLboolean Shader::CompileShaderFromFile(GLenum shader_type, std::string const& file_name)
	{

		std::ifstream shaderFile(file_name, std::ifstream::in);
		if (!shaderFile) {
			errorMessage_ = "Error opening file " + file_name;
			return GL_FALSE;
		}

		if (programHandle_ <= 0)
		{
			programHandle_ = glCreateProgram();
			if (0 == programHandle_)
			{
				errorMessage_ = "Unable to create program handle.";
				return GL_FALSE;
			}
		}

		// Get source code in file
		std::stringstream buffer;
		buffer << shaderFile.rdbuf();
		shaderFile.close();
		std::string fileCode = buffer.str();

		// Create shader handle
		GLuint shaderHandle = glCreateShader(shader_type);
		if (!shaderHandle)
		{
			errorMessage_ = "Unable to create shader handle.";
			return GL_FALSE;
		}

		// Load shader source code into shader object
		char const* file_code_in_cstr = fileCode.c_str();
		glShaderSource(shaderHandle, 1, &file_code_in_cstr, NULL);

		// Compile the shader
		glCompileShader(shaderHandle);


		// Check for compilation errors
		GLint compile_status;
		glGetShaderiv(shaderHandle, GL_COMPILE_STATUS, &compile_status);
		if (compile_status != GL_TRUE)
		{
			GLint infoLogLength;
			glGetShaderiv(shaderHandle, GL_INFO_LOG_LENGTH, &infoLogLength);
			std::string info_log(infoLogLength, '\0');
			glGetShaderInfoLog(shaderHandle, infoLogLength, nullptr, &info_log[0]);
			errorMessage_ = "Shader compilation failed" + info_log;
			glDeleteShader(shaderHandle); // Clean up
			return GL_FALSE;
		}

		// Attach the compiled shader to the program
		glAttachShader(programHandle_, shaderHandle);
		glDeleteShader(shaderHandle); // The shader can be deleted after attaching
		return GL_TRUE;
	}


	GLboolean Shader::LinkShaderProgram()
	{
		glLinkProgram(programHandle_);
		GLint linkStatus;
		glGetProgramiv(programHandle_, GL_LINK_STATUS, &linkStatus);
		if (!linkStatus)
		{
			errorMessage_ = "Failed to link shader program\n";
			GLint infoLogLength;
			glGetProgramiv(programHandle_, GL_INFO_LOG_LENGTH, &infoLogLength);

			if (infoLogLength > 0) {
				std::string infoLog(infoLogLength, '\0');
				GLsizei writtenLogLen;
				glGetProgramInfoLog
				(
					programHandle_, 
					infoLogLength, 
					&writtenLogLen, 
					&infoLog[0]
				);
				errorMessage_ += infoLog;
			}
			return GL_FALSE;
		}
		programLinked_ = GL_TRUE;
		return programLinked_;
	}


	GLboolean Shader::ValidateShaderProgram()
	{
		if (programHandle_ <= 0 || programLinked_ == GL_FALSE)
		{
			return GL_FALSE;
		}
		glValidateProgram(programHandle_);
		GLint validateStatus;
		glGetProgramiv(programHandle_, GL_VALIDATE_STATUS, &validateStatus);
		if (validateStatus == GL_FALSE) 
		{
			errorMessage_ = "Failed to validate shader program for current OpenGL context\n";
			GLint infoLogLength;
			glGetProgramiv(programHandle_, GL_INFO_LOG_LENGTH, &infoLogLength);
			if (infoLogLength > 0) {
				std::string infoLog(infoLogLength, '\0');
				GLsizei writtenLogLen;
				glGetProgramInfoLog
				(
					programHandle_, 
					infoLogLength, 
					&writtenLogLen, 
					&infoLog[0]
				);
				errorMessage_ += infoLog;
			}
			return GL_FALSE;
		}
		return GL_TRUE;
	}

	void Shader::UseShaderProgram()
	{
		if (programHandle_ > 0 && programLinked_ == GL_TRUE)
		{
			glUseProgram(programHandle_);
		}
	}

	GLuint Shader::GetProgramHandle() const
	{
		return programHandle_;
	}


	void Shader::SetShaderUniform(const std::string& variableName, GLboolean variableValue)
	{
		GLint location = glGetUniformLocation(programHandle_, variableName.c_str());
		if (location >= 0) 
		{
			glUniform1i(location, variableValue);
		}
		else 
		{
			std::cout << "Uniform variable " << variableName << " doesn't exist" << std::endl;
		}
	}

	void Shader::SetShaderUniform(const std::string& variableName, GLint variableValue)
	{
		GLint location = glGetUniformLocation(programHandle_, variableName.c_str());
		if (location >= 0)
		{
			glUniform1i(location, variableValue);
		}
		else
		{
			std::cout << "Uniform variable " << variableName << " doesn't exist" << std::endl;
		}
	}


	void Shader::SetShaderUniform(const std::string& variableName, GLfloat variableValue)
	{
		GLint location = glGetUniformLocation(programHandle_, variableName.c_str());
		if (location >= 0)
		{
			glUniform1f(location, variableValue);
		}
		else
		{
			std::cout << "Uniform variable " << variableName << " doesn't exist" << std::endl;
		}
	}

	void Shader::SetShaderUniform(const std::string& variableName, glm::vec2 variableValue)
	{
		GLint location = glGetUniformLocation(programHandle_, variableName.c_str());
		if (location >= 0)
		{
			glUniform2f(location, variableValue.x, variableValue.y);
		}
		else
		{
			std::cout << "Uniform variable " << variableName << " doesn't exist" << std::endl;
		}
	}

	void Shader::SetShaderUniform(const std::string& variableName, glm::vec3 variableValue)
	{
		GLint location = glGetUniformLocation(programHandle_, variableName.c_str());
		if (location >= 0)
		{
			glUniform3f(location, variableValue.x, variableValue.y, variableValue.z);
		}
		else
		{
			std::cout << "Uniform variable " << variableName << " doesn't exist" << std::endl;
		}
	}

	void Shader::SetShaderUniform(const std::string& variableName, glm::vec4 variableValue)
	{
		GLint location = glGetUniformLocation(programHandle_, variableName.c_str());
		if (location >= 0)
		{
			glUniform4f(location, variableValue.x, variableValue.y, variableValue.z, variableValue.w);
		}
		else
		{
			std::cout << "Uniform variable " << variableName << " doesn't exist" << std::endl;
		}
	}


}


