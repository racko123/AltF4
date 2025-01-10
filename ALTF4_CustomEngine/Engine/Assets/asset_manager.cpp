/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file    	asset_manager.cpp
\author  	Kok Rui Huang (ruihuang.kok@digipen.edu)    | 50%
\co-author  Lim Jun Kiat (junkiat.lim@digipen.edu)      | 50%
\brief    	The file contains definitions for the asset manager that find and loads assets
            into a map which other systems can access.
\log		18/09/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

#include "asset_manager.hpp"

//===================//
//  DEFINITIONS
//===================//

std::vector<Engine::FileDirectory> Engine::AssetManager::FindFiles(std::string const& directory)
{
    if (std::filesystem::exists(directory) == false) 
    {
        THROW_ERROR("Directory does not exist: " + directory);
    }

    std::vector<FileDirectory> directories;
    for (std::filesystem::directory_entry const& entry : std::filesystem::recursive_directory_iterator(directory))
    {
        if (entry.is_regular_file())
        {
            directories.emplace_back(std::make_pair(entry.path().string(), entry.path().stem().string()));
        }
    }
    return directories;
}

std::vector<Engine::FileDirectory> Engine::AssetManager::FindFiles(std::string const& directory, std::string const& fileExtension)
{
    if (std::filesystem::exists(directory) == false)
    {
        THROW_ERROR("Directory does not exist: " + directory);
    }

    std::vector<FileDirectory> directories;
    for (std::filesystem::directory_entry const& entry : std::filesystem::recursive_directory_iterator(directory))
    {
        if (entry.is_regular_file() && entry.path().extension() == fileExtension)
        {
            directories.emplace_back(std::make_pair(entry.path().string(), entry.path().stem().string()));
        }
    }
    return directories;
}

std::vector<Engine::FileDirectory> Engine::AssetManager::FindFiles(std::string const& directory, std::vector<std::string> const& fileExtension)
{
    if (std::filesystem::exists(directory) == false)
    {
        THROW_ERROR("Directory does not exist: " + directory);
    }

    std::vector<FileDirectory> directories;
    for (std::filesystem::directory_entry const& entry : std::filesystem::recursive_directory_iterator(directory))
    {
        if (entry.is_regular_file() && IsValidFileExtension(entry.path().extension().string(), fileExtension))
        {
            directories.emplace_back(std::make_pair(entry.path().string(), entry.path().stem().string()));
        }
    }
    return directories;
}

size_t Engine::AssetManager::LoadTextureFile(std::string const& filePath)
{
    if (std::filesystem::exists(filePath) == false)
    {
        THROW_ERROR("Texture File does not exist: " + filePath);
    }

    std::filesystem::path path(filePath);
   
    if (IsValidFileExtension(path.extension().string(), textureFileExtension) == false)
    {
        Window::Console::Log("Invalid Texture File Extension: " + path.extension().string());
    }

    std::string fileName = path.stem().string();

    if (textures_.find(fileName) != textures_.end())
    {
        Window::Console::Log("Replacing Texture File: " + fileName);
        textures_.erase(fileName);
    }

    Texture2D texture = TextureLoader::LoadTextureFile(path.string());
    textures_.emplace(fileName, texture);
    Window::Console::Log("Loaded Texture File: " + fileName);

    return textures_.size() - 1;
}

void Engine::AssetManager::LoadTextureFiles()
{
    textures_.clear();

    for (FileDirectory const& directory : FindFiles(textureFileDirectory, textureFileExtension))
    {
        Texture2D texture = TextureLoader::LoadTextureFile(directory.first);
        textures_.emplace(directory.second, texture);
        Window::Console::Log("Loaded Texture File: " + directory.second);
    }
}

size_t Engine::AssetManager::LoadAudioFile(AudioManager& manager, std::string const& filePath, AudioType audioType)
{
    if (std::filesystem::exists(filePath) == false)
    {
        THROW_ERROR("Audio File does not exist: " + filePath);
    }

    std::filesystem::path path(filePath);

    if (IsValidFileExtension(path.extension().string(), audioFileExtension) == false)
    {
        Window::Console::Log("Invalid Audio File Extension: " + path.extension().string());
    }

    std::string fileName = path.stem().string();

    if (audioType == AudioType::BGM)
    {
        if (music_.find(fileName) != music_.end())
        {
            Window::Console::Log("Replacing Music File: " + fileName);
            music_.erase(fileName);
        }

        music_.emplace(fileName, 
            std::move(AudioLoader::LoadAudioFile(manager, filePath, AudioType::BGM)));
        Window::Console::Log("Loaded Music File: " + fileName);
        return music_.size() - 1;
    }
    else
    {
        if (sounds_.find(fileName) != sounds_.end())
        {
            Window::Console::Log("Replacing Sound File: " + fileName);
            sounds_.erase(fileName);
        }

        sounds_.emplace(fileName,
            std::move(AudioLoader::LoadAudioFile(manager, filePath, AudioType::SFX)));
        Window::Console::Log("Loaded Sound File: " + fileName);
        return sounds_.size() - 1;
    }
}

void Engine::AssetManager::LoadAudioFiles(AudioManager& manager)
{
    music_.clear();
    sounds_.clear();  

    for (FileDirectory const& directory : FindFiles(musicFileDirectory, audioFileExtension))
    {
        music_.emplace(directory.second,
            std::move(AudioLoader::LoadAudioFile(manager, directory.first, AudioType::BGM)));
        Window::Console::Log("Loaded Music File: " + directory.second);
    }

    for (FileDirectory const& directory : FindFiles(soundFileDirectory, audioFileExtension))
    {
        sounds_.emplace(directory.second, 
            std::move(AudioLoader::LoadAudioFile(manager, directory.first, AudioType::SFX)));
        Window::Console::Log("Loaded Sound File: " + directory.second);
    }  
}


void Engine::AssetManager::LoadShaderFiles()
{
    shaders_.clear();

    for (FileDirectory const& directory : FindFiles(shaderFileDirectory, ".vert"))
    {
        std::string const& fileName = directory.second;
        std::string vertexSourceFile = directory.first;

        std::string fragmentSourceFile = shaderFileDirectory + fileName + ".frag";
        if (std::filesystem::exists(fragmentSourceFile)) 
        {
            shaders_[directory.second] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
            Window::Console::Log("Loaded Shader File: " + directory.second);
        }

        // std::string const& fileName = directory.second;
        // std::string vertexSourceFile = shaderFileDirectory + fileName + ".vert";
        // std::string fragmentSourceFile = shaderFileDirectory + fileName + ".frag";
        // shaders_[directory.second] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));

        //if (fileName.find("color") != std::string::npos)
        //{
        //    if (shaders_.find("color") == shaders_.end())
        //    {
        //        std::string vertexSourceFile = shaderFileDirectory + fileName + ".vert";
        //        std::string fragmentSourceFile = shaderFileDirectory + fileName + ".frag";
        //        shaders_["color"] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
        //    }
        //}
        //else if (fileName.find("texture") != std::string::npos)
        //{
        //    if (shaders_.find("texture") == shaders_.end())
        //    {
        //        std::string vertexSourceFile = shaderFileDirectory + fileName + ".vert";
        //        std::string fragmentSourceFile = shaderFileDirectory + fileName + ".frag";
        //        shaders_["texture"] = CreateShaderProgram(std::make_pair(vertexSourceFile, fragmentSourceFile));
        //    }
        //}
    }
}

void Engine::AssetManager::LoadFontFiles()
{
    fonts_.clear();
    for (FileDirectory const& directory : FindFiles(fontFileDirectory, fontFileExtension))
    {
        if (fonts_.find(directory.second) != fonts_.end())
        {
            Window::Console::Log("Replacing Font File: " + directory.second);
            fonts_.erase(directory.second);
        }
        auto newFont = std::make_unique<FontLoader>();
        newFont->LoadFont(directory.first);
        fonts_.emplace(directory.second, std::move(newFont));
        Window::Console::Log("Loaded Font File: " + directory.second);
    }
}

std::unordered_map<std::string, Engine::Texture2D> const& Engine::AssetManager::GetAllTextures() const
{
    return textures_;
}

Vector2D Engine::AssetManager::GetTextureSize(std::string const& fileName) const
{
    auto it = textures_.find(fileName);
    if (it == textures_.end())
    {
        THROW_ERROR("Texture not found: " + fileName);
    }
    return it->second.size;
}

GLuint Engine::AssetManager::GetTexture(std::string const& fileName) const
{
    auto it = textures_.find(fileName);
    if (it == textures_.end())
    {
        THROW_ERROR("Texture not found: " + fileName);
    }
    return it->second.index;
}

bool Engine::AssetManager::HasTexture(std::string const& fileName) const
{
    auto it = textures_.find(fileName);
    return (it != textures_.end());
}

std::unordered_map<std::string, Engine::Shader>& Engine::AssetManager::GetAllShaders()
{
    return shaders_;
}

Engine::Shader& Engine::AssetManager::GetShader(std::string const& fileName)
{
    auto it = shaders_.find(fileName);
    if (it == shaders_.end())
    {
        THROW_ERROR("Shader not found: " + fileName);
    }

    return it->second;
}

bool Engine::AssetManager::HasShader(std::string const& fileName) const
{
    auto it = shaders_.find(fileName);
    return (it != shaders_.end());
}

std::unordered_map<std::string, std::unique_ptr<Engine::FontLoader>>& Engine::AssetManager::GetAllFonts()
{
    return fonts_;
}

Engine::FontLoader* Engine::AssetManager::GetFont(std::string const& fileName)
{
    auto it = fonts_.find(fileName);
    if (it == fonts_.end())
    {
        THROW_ERROR("Font not found: " + fileName);
    }

    return it->second.get();
}

bool Engine::AssetManager::HasFont(std::string const& fileName) const
{
    auto it = fonts_.find(fileName);
    return (it != fonts_.end());
}

std::unordered_map<std::string, Engine::FMODSoundPtr> const& Engine::AssetManager::GetAllSounds() const
{
    return sounds_;
}

FMOD::Sound const& Engine::AssetManager::GetSound(std::string const& fileName) const
{
    auto it = sounds_.find(fileName);
    if (it == sounds_.end()) 
    {
       THROW_ERROR("Sound not found: " + fileName);
    }
    
    return *(it->second);
}

//this function checks whether a specific sound file exists in the assetmanager's collection of sounds
bool Engine::AssetManager::HasSound(std::string const& fileName) const
{
    auto it = sounds_.find(fileName);   //search for the audio file in the sound_ map
    return (it != sounds_.end());       //if the audio file was found, return true. else, return false
}

std::unordered_map<std::string, Engine::FMODSoundPtr> const& Engine::AssetManager::GetAllMusic() const
{
    return music_;
}

FMOD::Sound const& Engine::AssetManager::GetMusic(std::string const& fileName) const
{
    auto it = music_.find(fileName);
    if (it == music_.end())
    {
        THROW_ERROR("Music not found: " + fileName);
    }
    return *(it->second);
}

bool Engine::AssetManager::HasMusic(std::string const& fileName) const
{
    auto it = music_.find(fileName);
    return (it != music_.end());
}

std::string const& Engine::AssetManager::GetSoundFileDirectory() const
{
    return Engine::AssetManager::soundFileDirectory;
}

std::string const& Engine::AssetManager::GetMusicFileDirectory() const
{
    return Engine::AssetManager::musicFileDirectory;
}

std::string const& Engine::AssetManager::GetTextureFileDirectory() const
{
    return Engine::AssetManager::textureFileDirectory;
}

std::string const& Engine::AssetManager::GetShaderFileDirectory() const
{
    return Engine::AssetManager::shaderFileDirectory;
}

bool Engine::AssetManager::IsValidFileExtension(std::string const& fileExtension, std::vector<std::string> const& list)
{
    for (std::string const& item : list) if (fileExtension == item) return true;
    return false;
}

void Engine::AssetManager::Clear()
{
    textures_.clear();

    for (auto& [str, ptr] : music_)
    {
        ptr->release();
    }

    music_.clear();

    for (auto& [str, ptr] : sounds_)
    {
        ptr->release();
    }

    sounds_.clear();
    shaders_.clear();
    fonts_.clear();
}