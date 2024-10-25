 /*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		logic_component.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the Logic Component that holds the
			identifier for the behaviour to use for the Logic System.
\log		12/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __LOGIC_COMPONENT__ 
#define __LOGIC_COMPONENT__

//===================//
//  HEADERS
//===================//

// Provides the common interface for all components
#include "../../Components/component.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class LogicComponent : public Component
	{
		// members fully exposed to logic system
		friend class LogicSystem;

		public:
			// Name of the behaviour to use
			std::string behaviour;

			// Sets the flag if component is added with no valid behaviour when
			// playing. Note that the flag will be set to false when game stops.
			void SetNewStartFlag(bool flag) { newStartFlag = flag; }

		private:
			// When a new component is created with no behaviour
			// This flag will be set to active and call Start() on the first frame
			// that a valid behaviour is assigned when playing.
			bool newStartFlag{ false };

			// to cache the behaviour in case it get changed in run time
			std::string prevBehaviour{};
	};
}

#endif // end of __LOGIC_COMPONENT__