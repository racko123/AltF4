#include "event_system.hpp"

Engine::EventSystem::EventSystem()
	: eventCounter_(0), events_(), callbacks_()
{

}

void Engine::EventSystem::Unsubscribe(size_t identifier)
{
	for (auto it = events_.begin(); it != events_.end(); ++it)
	{
		if (it->second == identifier)
		{
			it = events_.erase(it);
		}
	}

	callbacks_.erase(identifier);
}

void Engine::EventSystem::Clear()
{
	eventCounter_ = 0;
	events_.clear();
	callbacks_.clear();
}