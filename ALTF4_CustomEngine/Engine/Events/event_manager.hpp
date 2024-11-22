/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       event_system.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the definitions for the Event System. The event system will
			handle communication between different components by dispatching and listening
			to events.
\log        24/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __EVENT_MANAGER__
#define __EVENT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// Event types
	enum class EventType : char
	{
		// Debug Events
		SetDebugDraw,		// Toggle debug draw, context = DebugDrawType (char)

		// Input Events
		OnKeyUp,			// Event triggered on key release, context = key type (int)
		OnKeyDown,			// Event triggered on key hold, context = key type (int)
		OnKeyTrigger,		// Event triggered on key press, context = key type (int)

		// Component Events
		OnAddComponent,		// Event triggered when a component is added
							// context = (name of component, object identifier) std::pair<std::string, size_t> 
		OnRemoveComponent,	// Event triggered when a component is removed 
							// context = (name of component, object identifier) std::pair<std::string, size_t>

		// Object Addition/Removal Events
		AddObject,
		RemoveObject,
		ResetObject,

		// Game State Events
		OnGameStateChange,	// Event trigger when game state is changed, context = game state (char)

		// Other Events
		UserDefined,		// Custom user defined event, context = event name (string)
	};

	// Default implementation uses char
	template<EventType T> struct EventTypeTraits { using ContextType = char; };

	// Input Event Type Traits
	template<> struct EventTypeTraits<EventType::OnKeyUp> { using ContextType = int; };
	template<> struct EventTypeTraits<EventType::OnKeyDown> { using ContextType = int; };
	template<> struct EventTypeTraits<EventType::OnKeyTrigger> { using ContextType = int; };

	// Component Event Type Traits
	template<> struct EventTypeTraits<EventType::OnAddComponent> { using ContextType = std::pair<std::string, size_t>; };
	template<> struct EventTypeTraits<EventType::OnRemoveComponent> { using ContextType = std::pair<std::string, size_t>; };

	// Object Addition/Removal Event Type Traits
	template<> struct EventTypeTraits<EventType::AddObject> { using ContextType = size_t; };
	template<> struct EventTypeTraits<EventType::RemoveObject> { using ContextType = size_t;};
	template<> struct EventTypeTraits<EventType::ResetObject> { using ContextType = std::string; };

	// User Event Type Traits
	template<> struct EventTypeTraits<EventType::UserDefined> { using ContextType = std::string; };

	// Stores the context in a shared pointer for the callback to process
	class EventContext
	{
		public:
			// Parameterised contructor to create an event context
			template<typename T>
			EventContext(EventType type, T const& context);

			// Returns a const reference to the event context.
			// Note that you have to explicitely define the type name for EventTypeTraits to process
			// the expected type this context returns.
			template<EventType Type, typename Context = typename EventTypeTraits<Type>::ContextType>
			Context const& GetContext() const;

			// Returns the event type this context is bound to
			EventType const GetEventType() const;

		private:
			// Event Type
			EventType type_;

			// Type index for validation
			std::type_index typeIndex_;

			// The shared pointer to the event context
			std::shared_ptr<void> context_;
	};

	// Identifier to represent the event callback registered
	using EventCallbackIdentifier = size_t;

	using EventCallback = std::function<void(EventContext const&)>;

	// Stores and manages events
	class EventManager
	{
		public:
			// Default constructor for event manager
			EventManager();

			// Registers the callback into the event manager and returns an identifier. Use this identifier to 
			// subscribe to the events you want to listen to.
			// The event callback should be any function declared like Function(EventContext const&)
			EventCallbackIdentifier RegisterCallback(EventCallback callback);

			// Remove the callback and unsubscribes the callback from all events. This identifier is obtained 
			// from CreateCallback.
			void DeleteCallback(EventCallbackIdentifier identifier);

			// Subscribes an event callback to the specificed event type via an identifier.
			template<EventType T>
			void Subscribe(EventCallbackIdentifier identifier);

			// Unsubscribes an event based on the identifier.
			template<EventType T>
			void Unsubscribe(EventCallbackIdentifier identifier);

			// Triggers all callbacks for an event type and passes a context (data). This data must
			// be explicitely type defined based on the event type. Default is char.
			template<EventType Type, typename Context = typename EventTypeTraits<Type>::ContextType>
			void Trigger(typename EventTypeTraits<Type>::ContextType const& context);

			// Clears all events and callbacks.
			void Clear();

		private:
			// Counter for designating a unique id for all callbacks
			size_t eventCounter_;
			// Multimap for associating events types to its identifiers
			std::multimap<EventType, EventCallbackIdentifier> events_;
			// Map to all event callbacks
			std::unordered_map<EventCallbackIdentifier, EventCallback> callbacks_;
	};
}

template<typename T>
Engine::EventContext::EventContext(EventType type, T const& context)
	: type_(type), typeIndex_(typeid(T)), context_(std::make_shared<T>(context))
{

}

template<Engine::EventType Type, typename Context>
Context const& Engine::EventContext::GetContext() const
{
	if (typeIndex_ != typeid(Context))
	{
		THROW_ERROR("Type index mismatch");
	}

	return *std::static_pointer_cast<Context>(context_);
}

template<Engine::EventType T>
void Engine::EventManager::Subscribe(EventCallbackIdentifier identifier)
{
	events_.emplace(T, identifier);
}

template<Engine::EventType T>
void Engine::EventManager::Unsubscribe(EventCallbackIdentifier identifier)
{
	auto range = events_.equal_range(T); // Get range of events for type T

	for (auto it = range.first; it != range.second; /**/) 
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
}

template<Engine::EventType Type, typename Context>
void Engine::EventManager::Trigger(typename EventTypeTraits<Type>::ContextType const& context)
{
	EventContext eventContext(Type, context);

	auto range = events_.equal_range(Type);

	for (auto it = range.first; it != range.second; ++it)
	{
		size_t identifier = it->second;

		if (callbacks_.find(identifier) != callbacks_.end())
		{
			callbacks_[identifier](eventContext);
		}
	}
}

#endif// __EVENT_MANAGER__