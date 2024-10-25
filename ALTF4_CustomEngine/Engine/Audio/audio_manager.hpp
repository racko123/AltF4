/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the audio manager.
			It handles playing of audio files and has an interface for adjusting
			audio-related settings.
\log        16/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_MANAGER__
#define __AUDIO_MANAGER__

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
	enum class AudioType : char
	{
		BGM,
		SFX
	};

	class AudioManager
	{
		public:
			AudioManager() { Initialise(); }
			~AudioManager() { Terminate(); }

			void LoadAudioFile(std::string const& fileName, AudioType type = AudioType::SFX);

		protected:
			void HandleResult(FMOD_RESULT result);
			void Initialise(int maxChannels = 512);
			void Terminate();

		private:
			FMOD::System* system;
	};	//end of class AudioManager

} //end of namespace Engine
 
#endif	// __AUDIO_MANAGER__