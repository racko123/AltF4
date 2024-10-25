/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the audio component class.
\log        16/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header  
#include "audio_manager.hpp"

// Provides the FMOD Error Checks
// Included here since it can only be included where FMOD_ErrorString is used
#include <fmod_errors.h>

//===================//
//  DEFINITION
//===================//

namespace Engine
{
    void AudioManager::LoadAudioFile(std::string const& fileName, AudioType type)
    {
        // Load sound
        FMOD::Sound* soundFile;
        
        // use default unless it is a BGM
        FMOD_MODE mode = (type == AudioType::BGM) ? FMOD_LOOP_NORMAL : FMOD_DEFAULT;
        FMOD_RESULT result = system->createSound(fileName.c_str(), mode, nullptr, &soundFile);
        HandleResult(result);     
    }

    void AudioManager::HandleResult(FMOD_RESULT result)
    {
        if (result != FMOD_OK)
        {
            std::ostringstream oss;
            oss << "FMOD Error: " << FMOD_ErrorString(result);
            THROW_ERROR(oss.str());
        }
    }

    void AudioManager::Initialise(int maxChannels)
	{
        // Create FMOD system
        FMOD_RESULT result = FMOD::System_Create(&system);
        HandleResult(result);

        // Initialize FMOD system
        result = system->init(maxChannels, FMOD_INIT_NORMAL, nullptr);
        HandleResult(result);
	}

    void AudioManager::Terminate()
    {
        // Clean up
        system->close();
        system->release();
    }

} // end of namespace Engine