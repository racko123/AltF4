#pragma once

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

namespace Engine
{
	enum class EventType : char
	{
		// System Events
		InitialiseSystem,	// Event to initialise a system
		UpdateSystem,		// Event to update a system
		TerminateSystem,	// Event to terminate a system
		PrintSystem,		// Event to print the system names

		// Input Events
		OnKeyUp,			// Event triggered on key release
		OnKeyDown,			// Event triggered on key hold
		OnKeyTrigger,		// Event triggered on key press

		// Other Events
		UserDefined,		// Custom user defined event referenced by name
	};

	template<EventType T> struct EventTypeTraits { using ContextType = char; };

	template<> struct EventTypeTraits<EventType::OnKeyUp> { using ContextType = int; };
	template<> struct EventTypeTraits<EventType::OnKeyDown> { using ContextType = int; };
	template<> struct EventTypeTraits<EventType::OnKeyTrigger> { using ContextType = int; };

	template<> struct EventTypeTraits<EventType::UserDefined> { using ContextType = std::string; };

	class EventContext
	{
		public:
			template<typename T>
			EventContext(T const& context);

			template<EventType Type, typename Context = typename EventTypeTraits<Type>::ContextType>
			Context const& GetContext() const;

		private:
			std::type_index typeIndex_;
			std::shared_ptr<void> context_;
	};

	using EventIdentifier = size_t;
	using EventCallback = std::function<void(EventContext const&)>;

	class EventSystem
	{
		public:
			EventSystem();
			template<EventType T>
			size_t Subscribe(EventCallback callback);
			void Unsubscribe(size_t identifier);
			template<EventType Type, typename Context = typename EventTypeTraits<Type>::ContextType>
			void Trigger(typename EventTypeTraits<Type>::ContextType const& context);
			void Clear();

		private:
			size_t eventCounter_;
			std::multimap<EventType, EventIdentifier> events_;
			std::unordered_map<EventIdentifier, EventCallback> callbacks_;
	};
}

template<typename T>
Engine::EventContext::EventContext(T const& context)
	: typeIndex_(typeid(T)), context_(std::make_shared<T>(context))
{

}

template<Engine::EventType Type, typename Context>
Context const& Engine::EventContext::GetContext() const
{
	if (typeIndex_ != typeid(Context))
	{
		THROW_ERROR("Type index mismatch: " + typeid(Context).name() + " | " + typeIndex_.name());
	}

	return *std::static_pointer_cast<Context>(context_);
}

template<Engine::EventType T>
size_t Engine::EventSystem::Subscribe(EventCallback callback)
{
	size_t identifier = eventCounter_++;
	events_.emplace(T, identifier);
	callbacks_.emplace(identifier, callback);
	return identifier;
}

template<Engine::EventType Type, typename Context>
void Engine::EventSystem::Trigger(typename EventTypeTraits<Type>::ContextType const& context)
{
	EventContext eventContext(context);

	auto range = events_.equal_range(Type);

	for (auto it = range.first; it != range.second; ++it)
	{
		size_t identifier = it->second;

		if (callbacks_.count(identifier))
		{
			callbacks_[identifier](eventContext);
		}
	}
}