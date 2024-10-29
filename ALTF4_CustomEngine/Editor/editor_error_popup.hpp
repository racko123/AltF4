/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		editor_error_popup.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the helper class EditorErrorPopUp to show
			a pop up window describing an error for the game editor.
\log		29/10/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __EDITOR_ERROR_POPUP__ 
#define __EDITOR_ERROR_POPUP__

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
	enum class ErrorType
	{
		Default,
		InvalidFileFormat
	};

	class ErrorPopUpHelper
	{
		public:
			// Renders the pop up error message in the editor
			void DrawErrorPopUp();

			// Create the pop up error message in the editor
			void ShowErrorPopUp(ErrorType type = ErrorType::Default, std::string errorMessage = "");

		private:
			bool showError_ = false;
			ErrorType errorType_{};
			std::string errorMessage_{};
	};
}
#endif // end of__EDITOR_ERROR_POPUP__