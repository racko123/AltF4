/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for a System base class that implements a
			common interface for all systems in the engine
\log		11/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main Header
#include "system.hpp"

//===================//
//  DECLARATION
//===================//
Engine::System::System(SystemServices& services)
	: services_(services), typeIndex_(std::type_index(typeid(*this)))
{

}

void Engine::System::ReceiveSystemMessage(SystemMessageIdentifier messageId)
{
	switch (messageId)
	{
		case SystemMessageIdentifier::Initialise:
			Initialise();
			services_.GetPerformanceViewer().InitialiseView(GetName());
			break;

		case SystemMessageIdentifier::Update:
			services_.GetPerformanceViewer().StartTimer(GetName());
			Update();
			services_.GetPerformanceViewer().EndTimer(GetName());
			break;

		case SystemMessageIdentifier::Terminate:
			Terminate();
			break;

		case SystemMessageIdentifier::DrawDebug:
			DrawDebug();
			break;

		case SystemMessageIdentifier::PrintName:
			Window::Console::Log("System: " + GetName());
			break;
	}
}