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
		UpdateGameObject
	};

	// save and load states for each change
	struct State
	{	
		ChangeType type;					// the type of change

		// object data
		size_t index;						// represents the true index
		size_t recordedIndex;				// represents the index that is captured
		std::vector<std::string> layers;	// the layers to assign for the game object
		nlohmann::ordered_json jsonFile;	// the data of the game object
	};

	class ChangeHistory
	{
		public:
			// parameterised constructor to initialise references to the game engine for changes
			ChangeHistory(Engine::GameEngine& engine);

			// records the current state of the game object
			void RecordState(size_t index, ChangeType type = ChangeType::UpdateGameObject);

			// clear all change logs
			void ClearLogs();

			// undo a change, reverting to a previous state for the game object
			bool UndoChange();

			// NOTE: RedoChange is experimental and may cause unexpected results due
			// to the nature of creating and destroying game objects
			// redo a change, reverting to a state previously undo-ed for the game object
			bool RedoChange();

		private:
			// Game Engine reference
			Engine::GameEngine& gameEngine_;
			
			// safety flag to ensure an empty state is not recorded on initialise
			bool isPreviousStateSet_ = false;

			// represents the prev state / state that is being tracked
			State prevState_;

			// the back log of state changes
			std::vector<State> backLogs_;

			// the front log of state changes
			std::vector<State> frontLogs_;
	};
}

#endif // end of __CHANGE_HISTORY__