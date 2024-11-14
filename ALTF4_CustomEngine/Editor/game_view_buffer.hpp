/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		game_view_buffer.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the game view buffer to render the game 
			view in the viewport of the imgui interface.
\log		11/10/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __GAME_VIEW_BUFFER__ 
#define __GAME_VIEW_BUFFER__

//===================//
//	HEADER
//===================//

// Include precompiled header for core engine
#include "../Engine/core_engine.hpp"

//===================//
//	DECLARATIONS
//===================//

namespace Editor
{
	class GameViewBuffer
	{
		public:
			// Create Frame Buffer using opengl
			void CreateGameViewBuffer();

			// Resize View Buffer if needed
			void ResizeGameViewBuffer();

			// Bind the Frame Buffer to record changes
			void GameViewBufferStart();

			// Unbind the Frame Buffer to stop recording changes
			void GameViewBufferEnd();

			// Get the Frame Buffer texture
			GLuint GetTexture();

			// Delete the Frame Buffer and Texture
			void DeleteGameViewBuffer();

		private:
			// Cache the height and width of the frame buffer
			GLint currentHeight_;
			GLint currentWidth_;

			// Handles to the frame buffer and texture
			GLuint frameBuffer_;
			GLuint texture_;
	};
}

#endif // end of __GAME_VIEW_BUFFER__