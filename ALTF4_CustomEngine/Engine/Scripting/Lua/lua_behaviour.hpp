/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		lua_behaviour.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the LuaBehaviour class, which 
            inherits from the Behaviour base class and allows for dynamic function bindings 
			to handle behaviour lifecycle events such as Start, Update, and Exit.
\log		14/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __LUA_BEHAVIOUR__ 
#define __LUA_BEHAVIOUR__

//===================//
//  HEADERS
//===================//

// Provides the Behaviour base class
#include "../behaviour.hpp"

//===================//
//  DECLARATIONS
//===================//

// Note: Since this file is small, definitions will be implemented inline instead

namespace Engine
{
	class LuaBehaviour : public Behaviour
	{
		public:
			// Start function override for LuaBehaviour
			void Start(size_t identifier) override
			{
				if (startFunction_) startFunction_(identifier);
			}

			// Update function override for LuaBehaviour
			void Update(size_t identifier) override
			{
				if (updateFunction_) updateFunction_(identifier);
			}

			// Exit function override for LuaBehaviour
			void Exit(size_t identifier) override
			{
				if (exitFunction_) exitFunction_(identifier);
			}

			// Sets the function pointers for LuaBehaviour
			void SetBehaviour(std::function<void(size_t)> const& startFunction,
							  std::function<void(size_t)> const& updateFunction,
							  std::function<void(size_t)> const& exitFunction)
			{ 
				startFunction_ = startFunction;
				updateFunction_ = updateFunction;
				exitFunction_ = exitFunction;
			}

		private:
			// The function pointers for the class
			std::function<void(size_t)> startFunction_;
			std::function<void(size_t)> updateFunction_;
			std::function<void(size_t)> exitFunction_;
	};
}

#endif // end of __LUA_BEHAVIOUR__