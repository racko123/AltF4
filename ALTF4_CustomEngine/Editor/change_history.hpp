/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		change_history.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the Change History class that tracks the
			history of changes by the editor. This allows the user to undo and redo
			changes as needed.
\log		18/11/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __CHANGE_HISTORY__ 
#define __CHANGE_HISTORY__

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
	// type of change
	enum class ChangeType : char
	{
		CreateGameObject,
		DestroyGameObject,
		UpdateComponent
	};

	// save and load states for each change
	struct State
	{
		size_t index;
		ChangeType type;
		std::vector<std::string> layers;
		nlohmann::ordered_json jsonFile;
	};

	class ChangeHistory
	{
		public:
			// parameterised constructor to initialise references to the game engine for changes
			ChangeHistory(Engine::GameEngine& engine);

			// records the current state of the game object
			void RecordState(size_t index, ChangeType type = ChangeType::UpdateComponent);

			// undo a change, reverting to a previous state for the game object
			bool UndoChange();

			// setting it back to the original state before undo for the game object
			//bool RedoChange();

			// applies the state recorded directly to the game object
			void ApplyState(State const& state);

		private:
			// Game Engine reference
			Engine::GameEngine& gameEngine_;
			
			// safety flag to ensure an empty state is not recorded on initialise
			bool isCurrentStateSet = false;

			// represents the current state / state that is being tracked
			State currentState;

			// the back log of state changes
			std::stack<State> backlog;

			// the log of undos meant for reverting back to the original state before the undo
			// std::stack<State> frontlog;
	};
}

#endif // end of __CHANGE_HISTORY__