/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		game_view_buffer.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains definitions of the game view buffer to render the game
			view in the viewport of the imgui interface.
\log		11/10/24 - Create file
*/
//========================================================================================//

//===================//
//	HEADER
//===================//

// Include precompiled header for core engine
#include "game_view_buffer.hpp"

//===================//
//	DEFINITIONS
//===================//

void Editor::GameViewBuffer::CreateGameViewBuffer()
{
	// Setup viewport and framebuffer for game rendering
	glGenFramebuffers(1, &frameBuffer_);
	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer_);
	glGenTextures(1, &texture_);
	glBindTexture(GL_TEXTURE_2D, texture_);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, Window::GLFWApplication::windowWidth,
		Window::GLFWApplication::windowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	currentHeight_ = Window::GLFWApplication::windowHeight;
	currentWidth_ = Window::GLFWApplication::windowWidth;
}

void Editor::GameViewBuffer::ResizeGameViewBuffer()
{
	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer_);
	glBindTexture(GL_TEXTURE_2D, texture_);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, Window::GLFWApplication::windowWidth, 
		Window::GLFWApplication::windowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Editor::GameViewBuffer::GameViewBufferStart()
{
	if (currentHeight_ != Window::GLFWApplication::windowHeight ||
		currentWidth_ != Window::GLFWApplication::windowWidth)
	{
		ResizeGameViewBuffer();
		currentHeight_ = Window::GLFWApplication::windowHeight;
		currentWidth_ = Window::GLFWApplication::windowWidth;
	}

	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer_);
}

void Editor::GameViewBuffer::GameViewBufferEnd()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLuint Editor::GameViewBuffer::GetTexture()
{
	return texture_;
}

void Editor::GameViewBuffer::DeleteGameViewBuffer()
{
	// Delete the texture
	if (texture_ != 0)
	{
		glDeleteTextures(1, &texture_);
		texture_ = 0;
	}

	// Delete the framebuffer
	if (frameBuffer_ != 0)
	{
		glDeleteFramebuffers(1, &frameBuffer_);
		frameBuffer_ = 0;
	}
}