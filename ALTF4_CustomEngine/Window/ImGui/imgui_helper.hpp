#pragma once

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

namespace Window
{
	class ImGuiHelper
	{
		public:
			void Initialise(GLFWwindow* window);
			void UpdateStart();
			void UpdateEnd();
			void Terminate();
	};
}