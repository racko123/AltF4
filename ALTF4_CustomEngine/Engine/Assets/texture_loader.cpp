/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		texture_loader.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the loading of texture.
@log		18/09/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

#define STB_IMAGE_IMPLEMENTATION
#include "texture_loader.hpp"

//===================//
//  DEFINITION
//===================//

Engine::Texture2D Engine::TextureLoader::LoadTextureFile(std::string const& filePath)
{
    // tell stb_image.h to flip loaded texture's on the y-axis.
    stbi_set_flip_vertically_on_load(true);

    // Generate and bind texture
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    // Set texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Set texture filtering parameters
    // GL_NEAREST instead of GL_LINEAR scales up the textures by enlarging the pixels
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // Load image, create texture and generate mipmaps
    int width, height, nrChannels;
    unsigned char* data = stbi_load(filePath.c_str(), &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        THROW_ERROR("Failed to load texture: " + filePath);
    }

    // Free the data 
    stbi_image_free(data);

    // Store the data in a texture container
    Texture2D textureContainer;
    textureContainer.size.Set(static_cast<float>(width), static_cast<float>(height));
    textureContainer.index = texture;
    return textureContainer;
}