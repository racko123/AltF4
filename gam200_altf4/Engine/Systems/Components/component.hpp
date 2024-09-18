/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations for a base Component class that implements a
			common interface for all components in the engine.
\log        11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COMPONENT__ 
#define __COMPONENT__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// A base class to represent a component for a game object
	class Component
	{
		public:
			// Virtual destructor for component class.
			virtual ~Component() = default;

			// Pure virtual serializer for component class to 
			// return a string with all its values.
			// virtual std::string Serialize()
			// {
			// 	   std::ostringstream stream;
			// 	   stream << std::endl;
			// 	   return stream.str();
			// }
			virtual std::string Serialize() = 0;

			// Pure virtual deserializer for component class to 
			// take in a string and write the values.		
			// virtual void Deserialize(std::string const& data)
			// {
			//     std::istringstream stream{ data };
			//     char c;
			//     stream >> c;
			// }
			virtual void Deserialize(std::string const& data) = 0;
	};
}
#endif __COMPONENT__