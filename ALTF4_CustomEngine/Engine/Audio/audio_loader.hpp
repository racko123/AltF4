/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_loader.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the declarations of the AudioLoader struct.
            It is responsible for loading audio files.
\log        22/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_LOADER__
#define __AUDIO_LOADER__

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
	// unique ptr wrapper for sounds
	//struct FMODSoundDeleter
	//{
	//	inline void operator()(FMOD::Sound* sound) const
	//	{
	//		if (sound != nullptr)
	//		{
	//			sound->release();
	//			sound = nullptr;
	//		}
	//	}
	//};
	using FMODSoundPtr = FMOD::Sound*; // std::unique_ptr<FMOD::Sound, FMODSoundDeleter>;

	// Forward declaration
	class AudioManager;

	// audio type
	enum class AudioType : char
	{
		BGM,
		SFX
	};

	//this struct loads the audio
	struct AudioLoader
	{
		//loads the audio file and returns a unique pointer by rvo
		static FMODSoundPtr LoadAudioFile(AudioManager& manager, std::string const& filePath, AudioType type);
	};
}

#endif //end of __AUDIO_LOADER__