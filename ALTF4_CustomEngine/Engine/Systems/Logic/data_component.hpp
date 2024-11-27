/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		data_component.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the Logic Component that holds the
			data for the behaviour to use for the Logic System.
\log		12/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __DATA_COMPONENT__ 
#define __DATA_COMPONENT__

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
	class DataComponent : public Component
	{
		// members fully exposed to logic system
		friend class LogicSystem;

		public:
			// data stored in the form of a string
			std::string value;
	};
}

#endif // end of __DATA_COMPONENT__