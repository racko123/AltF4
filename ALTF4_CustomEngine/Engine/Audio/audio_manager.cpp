/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file implements the AudioManager class. It is responsible for
            initializing and managing audio playback through FMOD.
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
    // This is the constructor
    AudioManager::AudioManager(int maxChannels) : system_(nullptr, FMODSystemDeleter())
    {
        FMOD::System* newSystem = nullptr;

        //create FMOD system
        FMOD_RESULT result = FMOD::System_Create(&newSystem);
        CheckFMODResult(result);    //check if the FMOD system was created successfully

        //initialize FMOD system
        result = newSystem->init(maxChannels, FMOD_INIT_NORMAL, nullptr);
        CheckFMODResult(result);    //check if the FMOD system was initialised successfully

        //transfer newSystem to system_ to manage its lifetime through the FMODSystemDeleter
        system_.reset(newSystem);
    }

    // This function a sound immediately without creating an audio channel.
    void AudioManager::PlayAudioOneShot(FMOD::Sound const& sound, float volume)
    {
        char soundName[256]; // Buffer to hold the sound name
        FMOD_RESULT result = const_cast<FMOD::Sound*>(&sound)->getName(soundName, sizeof(soundName));
        CheckFMODResult(result);

        FMOD::Channel* channel = nullptr;

        if (soundMap_.find(soundName) == soundMap_.end())
        {
            soundMap_[soundName] = channel;
        }
        else
        {
            channel = soundMap_[soundName];
        }   

        //plays a sound
        //(Sound *sound, ChannelGroup *channelgroup, bool paused, Channel **channel);
        result = system_->playSound(const_cast<FMOD::Sound*>(&sound), nullptr, false, &channel);
        CheckFMODResult(result);    //check if the audio was played successfully

        if (channel != nullptr)         //if something is playing,
        {
            if (volume >= 0.f && volume <= 1.f) //if the provided volume is within the 0.f to 1.f range,
            { channel->setVolume(volume); }     //set the volume of that channel according to the provided param
            else                                //otherwise,
            { channel->setVolume(1.f); }        //set volume to 1.f;  
        }
    }   

    // This function creates and plays a new audio channel
    FMOD::Channel* AudioManager::CreateAudioChannel(FMOD::Sound const& sound)
    {
        FMOD::Channel* channel = nullptr;
        //plays a sound
        //(Sound *sound, ChannelGroup *channelgroup, bool paused, Channel **channel);
        FMOD_RESULT result = system_->playSound(const_cast<FMOD::Sound*>(&sound), nullptr, false, &channel);
        CheckFMODResult(result);    //check if the audio was played successfully

        //return the channel for this audio channel, can be used to modify
        return channel;
    }

    // This function updates the FMOD system
    void AudioManager::UpdateFMODSystem()
    {
        system_->update();
    }

    // This function checks the result of FMOD operations
    void AudioManager::CheckFMODResult(FMOD_RESULT result)
    {
        if (result != FMOD_OK)  //FMOD_OK means no errors.      if there are errors,
        {
            std::ostringstream oss;
            oss << "FMOD Error: " << FMOD_ErrorString(result);  //print error string to the output stream
            THROW_ERROR(oss.str());                             //and throw error
        }
    }

    // This function sets the master volume for the audio system
    void AudioManager::SetMasterVolume(float volume)
    {
        FMOD::ChannelGroup* masterGroup;
        system_->getMasterChannelGroup(&masterGroup);
        masterGroup->setVolume(volume);
    }

    // This function returns the current master volume of the audio system
    float AudioManager::GetMasterVolume() const
    {
        float volume{};
        FMOD::ChannelGroup* masterGroup;
        system_->getMasterChannelGroup(&masterGroup);
        masterGroup->getVolume(&volume);
        return volume;
    }

    // This function clears all the sound channels and sound mappings
    void AudioManager::Clear()
    {
        soundMap_.clear();
    }

} // end of namespace Engine