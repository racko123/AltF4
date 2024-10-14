/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		cpp_behaviour.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the CppBehaviour class,
            which extends the Behaviour class to implement C++ script behavior 
            with access to system services.
\log		14/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CPP_BEHAVIOUR__ 
#define __CPP_BEHAVIOUR__

//===================//
//  HEADERS
//===================//

// Provides the Behaviour base class
#include "../behaviour.hpp"

// Provides the services system class for easy access
#include "../../Systems/system_services.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class CppBehaviour : public Behaviour
	{
		public:
			// Parameterised constructor for dependency injection of SystemServices
			CppBehaviour(SystemServices& services) : services_(services) {}

			// Forward pure virtual functions from Behaviour
			using Behaviour::Start;
			using Behaviour::Update;
			using Behaviour::Exit;

		protected:
			// Reference to the system services
			SystemServices& services_;
	};
}

#endif // end of __CPP_BEHAVIOUR__