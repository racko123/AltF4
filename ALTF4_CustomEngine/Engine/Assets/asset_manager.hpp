/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file    	asset_manager.hpp
\author  	Kok Rui Huang (ruihuang.kok@digipen.edu)	| 50%
\co-author  Lim Jun Kiat (junkiat.lim@digipen.edu)      | 50%
\brief    	The file contains declarations for the asset manager that find and loads assets
			into a map which other systems can access.
\log		18/09/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ASSET_MANAGER__ 
#define __ASSET_MANAGER__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Helper class to load audio files
#include "../Audio/audio_loader.hpp"

// Helper class to load font files
#include "../Font/font_loader.hpp"

// Helper class to load texture files
#include "texture_loader.hpp"

// Helper class to load shader files
#include "shader_loader.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	// forward declaration for audio manager to resolve dependencies
	class AudioManager;

	// alias for pair of strings, first = file path, second = file name
	using FileDirectory = std::pair<std::string, std::string>;

	class AssetManager
	{
		public:
			// Load texture files
			size_t LoadTextureFile(std::string const& filePath);
			void LoadTextureFiles();

			// Load audio files
			size_t LoadAudioFile(AudioManager& manager, std::string const& filePath, AudioType audioType = AudioType::SFX);
			void LoadAudioFiles(AudioManager& manager);

			// Load shader files (Requires both .vert and .frag with the same file name)
			void LoadShaderFiles();

			// Load animation files
			// void LoadAnimationFiles();
			// animations_.emplace(fileName, std::move(AnimationLoader::LoadAnimationFile(fileName)));

			// Load font files
			void LoadFontFiles();

			// Get assets
			std::unordered_map<std::string, Texture2D> const& GetAllTextures() const;
			Vector2D GetTextureSize(std::string const& fileName) const;
			GLuint GetTexture(std::string const& fileName) const;
			bool HasTexture(std::string const& fileName) const;
	
			std::unordered_map<std::string, FMODSoundPtr> const& GetAllSounds() const;
			FMOD::Sound const& GetSound(std::string const& fileName) const;

			//this function checks whether a specific sound file exists in the assetmanager's collection of sounds
			bool HasSound(std::string const& fileName) const;

			// function to get all music or a specific music file
			std::unordered_map<std::string, FMODSoundPtr> const& GetAllMusic() const;
			FMOD::Sound const& GetMusic(std::string const& fileName) const;

			//this function checks whether a specific music file exists in the assetmanager's collection of music
			bool HasMusic(std::string const& fileName) const;

			// function get all shader or a specific shader file
			std::unordered_map<std::string, Shader>& GetAllShaders();
			Shader& GetShader(std::string const& fileName);

			// check if shader file exist
			bool HasShader(std::string const& fileName) const;

			// function to get all fonts or a specific font file
			std::unordered_map<std::string, std::unique_ptr<FontLoader>>& GetAllFonts();
			FontLoader* GetFont(std::string const& fileName);

			// check if font file exist
			bool HasFont(std::string const& fileName) const;

			// Getter for sound file directory
			std::string const& GetSoundFileDirectory() const;

			// Getter for music file directory
			std::string const& GetMusicFileDirectory() const;

			// Getter for texture file directory
			std::string const& GetTextureFileDirectory() const;

			// Getter for shader file directory
			std::string const& GetShaderFileDirectory() const;

			// Clear all assets
			void Clear();

		protected:
			// Directories for all the assets
			static inline std::string const soundFileDirectory = "Assets/Audio/SFX/";
			static inline std::string const musicFileDirectory = "Assets/Audio/BGM/";
			static inline std::string const textureFileDirectory = "Assets/Textures/";
			static inline std::string const shaderFileDirectory = "Assets/Shaders/";
			static inline std::string const fontFileDirectory = "Assets/Fonts/";

			// File Extensions
			static inline std::vector<std::string> const audioFileExtension{ ".mp3", ".wav" };
			static inline std::vector<std::string> const textureFileExtension{ ".jpg", ".png" };
			static inline std::vector<std::string> const shaderFileExtension{ ".vert", ".frag" };
			static inline std::vector<std::string> const fontFileExtension{ ".ttf" };

			// Validate if file extension is within the list
			bool IsValidFileExtension(std::string const& fileExtension, std::vector<std::string> const& list);

			// Helper functions to find files in directory
			std::vector<FileDirectory> FindFiles(std::string const& directory);
			std::vector<Engine::FileDirectory> FindFiles(std::string const& directory, std::string const& fileExtension);
			std::vector<Engine::FileDirectory> FindFiles(std::string const& directory, std::vector<std::string> const& fileExtension);

		private:
			// Storage for assets
			std::unordered_map<std::string, Texture2D> textures_;
			std::unordered_map<std::string, FMODSoundPtr> music_;
			std::unordered_map<std::string, FMODSoundPtr> sounds_;
			std::unordered_map<std::string, Shader> shaders_;
			//std::unordered_map<std::string, Animation> animations_;
			std::unordered_map<std::string, std::unique_ptr<FontLoader>> fonts_;
	};
}

#endif// __ASSET_MANAGER__  