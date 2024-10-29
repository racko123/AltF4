/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		editor_error_popup.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains definitions of the helper class EditorErrorPopUp to show
			a pop up window describing an error for the game editor.
\log		29/10/24 - Create file
*/
//========================================================================================//

//===================//
//	HEADER
//===================//

// Include precompiled header for core engine
#include "editor_error_popup.hpp"

//===================//
//	DEFINITIONS
//===================//

void Editor::ErrorPopUpHelper::ShowErrorPopUp(ErrorType type, std::string errorMessage)
{
	errorType_ = type;
	errorMessage_ = errorMessage;
	showError_ = true;
}

void Editor::ErrorPopUpHelper::DrawErrorPopUp()
{
	if (showError_ == true)
	{
		ImGui::OpenPopup("Error");
		showError_ = false;
	}

	if (ImGui::BeginPopupModal("Error", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove))
	{
		ImVec2 popupSize(800, 90);
		ImGui::SetWindowSize(popupSize);
		ImVec2 center = ImGui::GetMainViewport()->Size;
		ImVec2 popupPos((center.x - popupSize.x) * 0.5f, (center.y - popupSize.y) * 0.5f);
		ImGui::SetWindowPos(popupPos);

		switch (errorType_)
		{
			case ErrorType::InvalidFileFormat:
				ImGui::Text("INVALID FILE FORMAT");
				ImGui::Text(errorMessage_.c_str());
				break;

			default:
				ImGui::Text("UNKNOWN ERROR ENCOUNTERED");
				ImGui::Text(errorMessage_.c_str());
				break;
		}
		
		if (ImGui::Button("OK"))
		{
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}
}