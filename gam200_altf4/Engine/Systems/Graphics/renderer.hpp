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


namespace Graphics
{
	// Set the RGBA background color of window using floats
	void SetBackgroundColor(float, float, float, float);

	// Set the RGBA background color of window using int
	void SetBackgroundColor(int, int, int, int);

	void InitialiseShaderProgram(std::vector<ShaderSourceFiles> const&);
	
	class Shader
	{
	public:

		GLboolean CompileShaderFromFile(GLenum shader_type, std::string const& file_name);
		GLboolean LinkShaderProgram();
		GLboolean ValidateShaderProgram();
		std::string PrintErrorMessage();

	private:
		GLuint programHandle_ = 0;
		GLboolean programLinked_ = GL_FALSE; // has the program successfully linked?
		std::string errorMessage_; // log for OpenGL compiler and linker messages

	};

	extern std::vector<Shader> shaderProgramContainer;

	
}




#endif /* __RENDERER__  */