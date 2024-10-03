/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       event_system.cpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the definitions for the Event System. The event system will 
			handle communication between different components by dispatching and listening 
			to events.
\log        24/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "event_manager.hpp"

//===================//
//  DEFINITION
//===================//

Engine::EventManager::EventManager()
	: eventCounter_(0), events_(), callbacks_()
{

}

Engine::EventCallbackIdentifier Engine::EventManager::RegisterCallback(EventCallback callback)
{
	size_t identifier = eventCounter_++;
	callbacks_.emplace(identifier, callback);
	return identifier;
}

void Engine::EventManager::DeleteCallback(EventCallbackIdentifier identifier)
{
	for (auto it = events_.begin(); it != events_.end(); /**/)
	{
		if (it->second == identifier)
		{
			it = events_.erase(it);
		}
		else
		{
			++it;
		}
	}

	callbacks_.erase(identifier);
}

void Engine::EventManager::Clear()
{
	eventCounter_ = 0;
	events_.clear();
	callbacks_.clear();
}

Engine::EventType const Engine::EventContext::GetEventType() const
{
	return type_;
}
