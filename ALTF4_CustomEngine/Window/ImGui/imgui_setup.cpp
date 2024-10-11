/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		imgui_setup.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains definitions for ImGUI
\log		11/10/24 - Create file
*/
//========================================================================================//

// External Linkage for ImGui 
// 
// Note: This file implements the definitions for the header files
// included in pch.hpp. This must only be defined once. Note that you
// do not have to do anything to this file unless you include a specific
// header from imgui that is missing a definition, in which you may add on
// to the cpp files listed here. 
// 
// THIS FILE SHOULD NOT BE INCLUDED IN ANY FILES
// THE HEADERS HAVE BEEN DECLARED IN PCH.HPP
//

// main files for imgui
#include "imgui.cpp"
#include "imgui_demo.cpp"
#include "imgui_draw.cpp"
#include "imgui_widgets.cpp"
#include "imgui_tables.cpp"

// backends for glfw & opengl support
#include "backends/imgui_impl_opengl3.cpp"
#include "backends/imgui_impl_glfw.cpp"

// c++ stdlib support
#include "misc/cpp/imgui_stdlib.cpp"