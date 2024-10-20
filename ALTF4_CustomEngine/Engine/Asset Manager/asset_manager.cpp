/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
@file    	texture_loader.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the functions that
            will automatically load images from the image folder
@log		26/08/2024 - Created file
*//*__________________________________________________________________________*/

//===================//
//  HEADERS
//===================//
#define STB_IMAGE_IMPLEMENTATION
#include "asset_manager.hpp"


namespace Engine
{

    AssetManager::AssetManager(GameObjectManager& gameObjectManager_, ComponentManager& componentManager_)
        : gameObjectManager(gameObjectManager_), componentManager(componentManager_)
    {
        LoadTexture();
    }


    void AssetManager::LoadTexture()
    {
        std::string imagePath = std::filesystem::current_path().string() + "/Assets/Textures";
        int counter = 0;
        while (!std::filesystem::exists(imagePath))
        {
            std::cout << "Image path ERROR" << std::endl;
            std::string backUpPath = std::filesystem::current_path().string();
            for (int i = 0; i < counter; ++i)
            {
                backUpPath += "../";
            }
            backUpPath += "Assets/Textures";
            imagePath = backUpPath;
            ++counter;
            if (counter == 3)
            {
                std::exit(EXIT_FAILURE);
            }
        }

        for (const auto& entry : std::filesystem::directory_iterator(imagePath))
        {
            // Full file path 
            std::string filePath = entry.path().string();
            // Extract the filename without extension
            std::string fileName = entry.path().stem().string();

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
                std::cout << "Failed to load texture: " << fileName << std::endl;
                std::exit(EXIT_FAILURE);
            }

            // Free the data 
            stbi_image_free(data);

            // Store texture in map
            textureImageMap[fileName] = texture;
        }
    }


    void AssetManager::LoadPrefab()
    {
        prefab.clear();
        std::vector<std::pair<std::string, GameObject>> const& prefabList = gameObjectManager.GetPrefabList();
       
        for (size_t i = 0; i < prefabList.size(); ++i)
        {
            Prefab objectPrefab;
            
            GameObject gameIndex = prefabList[i].second;
            if (gameObjectManager.IsComponentActive<TransformComponent>(gameIndex))
            {
                objectPrefab.transformComponent = gameObjectManager.GetComponent<TransformComponent>(gameIndex);
                objectPrefab.componentsName.emplace_back("TransformComponent");
            }

            if (gameObjectManager.IsComponentActive<ColorComponent>(gameIndex))
            {
                objectPrefab.colorComponent = gameObjectManager.GetComponent<ColorComponent>(gameIndex);
                objectPrefab.componentsName.emplace_back("ColorComponent");
            }

            if (gameObjectManager.IsComponentActive<TextureComponent>(gameIndex))
            {
                objectPrefab.textureComponent = gameObjectManager.GetComponent<TextureComponent>(gameIndex);
                objectPrefab.componentsName.emplace_back("TextureComponent");
            }

            if (gameObjectManager.IsComponentActive<CollisionComponent>(gameIndex))
            {
                objectPrefab.collisionComponent = gameObjectManager.GetComponent<CollisionComponent>(gameIndex);
                objectPrefab.componentsName.emplace_back("CollisionComponent");
            }

            if (gameObjectManager.IsComponentActive<PhysicsComponent>(gameIndex))
            {
                objectPrefab.physicsComponent = gameObjectManager.GetComponent<PhysicsComponent>(gameIndex);
                objectPrefab.componentsName.emplace_back("PhysicsComponent");
            }

            if (gameObjectManager.IsComponentActive<LogicComponent>(gameIndex))
            {
                objectPrefab.logicComponent = gameObjectManager.GetComponent<LogicComponent>(gameIndex);
                objectPrefab.componentsName.emplace_back("LogicComponent");
            }
            prefab[prefabList[i].first] = objectPrefab;
        }
    }
}