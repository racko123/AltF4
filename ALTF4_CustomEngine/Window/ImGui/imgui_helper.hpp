/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		imgui_helper.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the ImGui Helper class to initialise,
			update and terminate the ImGui systems.
\log		11/10/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __IMGUI_HELPER__ 
#define __IMGUI_HELPER__

//===================//
//	HEADER
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//	DECLARATIONS
//===================//

namespace Window
{
	// Provides a helper class to load ImGui
	class ImGuiHelper
	{
		public:
			// Initialise the ImGui interface with GLFW
			void Initialise(GLFWwindow* window);

			// The start of the ImGui interface, call this function before any ImGui functions
			void UpdateStart();

			// The end of the ImGUI interface, call this function after ALL ImGui functions
			void UpdateEnd();

			// Terminates the ImGui interface
			void Terminate();
	};
}

#endif // end of __IMGUI_HELPER__