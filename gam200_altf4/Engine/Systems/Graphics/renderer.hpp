/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		renderer.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Renderer. This will
			contain the various functions for rendering.
@log		18/09/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __RENDERER__ 
#define __RENDERER__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATION
//===================//
using ShaderSourceFiles = std::pair<std::string, std::string>;

enum ShaderType
{
	VERTEX_SHADER = GL_VERTEX_SHADER,
	FRAGMENT_SHADER = GL_FRAGMENT_SHADER
};


namespace Engine
{
	// Set the RGBA background color of window using floats
	void SetBackgroundColor(float, float, float, float);

	// Set the RGBA background color of window using int
	void SetBackgroundColor(int, int, int, int);

	
	
	class Shader
	{
	public:

		GLboolean CompileShaderFromFile(GLenum shader_type, std::string const& file_name);
		GLboolean LinkShaderProgram();
		GLboolean ValidateShaderProgram();
		std::string PrintErrorMessage();
		void UseShaderProgram();
		GLuint GetProgramHandle() const;
		void SetShaderUniform(const std::string& variableName, GLboolean variableValue );
		void SetShaderUniform(const std::string& variableName, GLint variableValue);
		void SetShaderUniform(const std::string& variableName, GLfloat variableValue);
		void SetShaderUniform(const std::string& variableName, glm::vec2 variableValue);
		void SetShaderUniform(const std::string& variableName, glm::vec3 variableValue);
		void SetShaderUniform(const std::string& variableName, glm::vec4 variableValue);
	private:
		GLuint programHandle_ = 0;
		GLboolean programLinked_ = GL_FALSE; // has the program successfully linked?
		std::string errorMessage_; // log for OpenGL compiler and linker messages

	};

	Shader CreateShaderProgram(ShaderSourceFiles const&);
}




#endif /* __RENDERER__  */