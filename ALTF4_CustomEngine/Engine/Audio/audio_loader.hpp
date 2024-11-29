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
	// Type alias
	using FMODSoundPtr = FMOD::Sound*;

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
		//this function loads the audio file and returns a unique pointer by rvo
		static FMODSoundPtr LoadAudioFile(
			AudioManager& manager,			// reference to audio manager which facilitates interactions with FMOD
			std::string const& filePath,	// path to the audio file
			AudioType type);				// audio type (BGM/SFX)
	};
}

#endif //end of __AUDIO_LOADER__