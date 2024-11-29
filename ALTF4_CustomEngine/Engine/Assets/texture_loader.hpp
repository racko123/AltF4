/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		texture_loader.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the definition for the loading of texture.
@log		18/09/2024 - Created file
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
	struct Texture2D
	{
		Vector2D size;
		GLuint index;
	};

	struct TextureLoader
	{
		//loads the texture file and returns a unique pointer by rvo
		static Texture2D LoadTextureFile(std::string const& filePath);
	};
}

#endif //end of __TEXTURE_LOADER__