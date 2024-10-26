/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       
\author     
\brief      
\log        
*/
//========================================================================================//

// Header Guard
#ifndef __TEXTURE_LOADER__
#define __TEXTURE_LOADER__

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
	struct TextureLoader
	{
		//loads the texture file and returns a unique pointer by rvo
		static GLuint LoadTextureFile(std::string const& filePath);
	};
}

#endif //end of __TEXTURE_LOADER__