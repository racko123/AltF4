/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		main.cpp
\author		Ang Jing Ting (a.jingting@digipen.edu)
\brief		This file contains the entry point of the application.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Pre-compiled headers for the core editor
#include "Editor/core_editor.hpp"

//===================//
//  DEFINITIONS
//===================//

int main()
{
	// Enable memory leak detection
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	// Wrap game loop inside game editor
	Editor::GameEditor gameEditor;
	gameEditor.SetGameMode(Editor::GameMode::Editor);
	gameEditor.Run();

	return 0;
}
