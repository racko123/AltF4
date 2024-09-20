/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/* !
@file    	ResourceLoader.h
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the functions that
			will automatically load images from the image folder
@log		26/08/2024 - Created file
*//*__________________________________________________________________________*/

//===================//
//  HEADERS GUARD
//===================//
#ifndef RESOURCE_LOADER_H
#define RESOURCE_LOADER_H

//===================//
//  HEADERS
//===================//
#include "../../Precompiled/pch.hpp"

/*                                                   objects with global scope
----------------------------------------------------------------------------- */
// Declaration of the extern image
extern std::unordered_map<std::string, GLuint> textureImageMap;

namespace Graphics 
{
	// Load the files in the Assets/Texture folder
	void LoadTexture();
}







#endif /* RESOURCE_LOADER_H */

