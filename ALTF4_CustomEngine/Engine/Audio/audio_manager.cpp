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

//===================//
//  DEFINITION
//===================//

namespace Engine
{

    //constructor for AudioManager
    AudioManager::AudioManager() : fmodSystem_(std::make_unique<FMOD::System>(system)) {}

    //helper function to help check whether fmod operations are successful
    void AudioManager::CheckFMODResult(FMOD_RESULT result)
    {
        if (result != FMOD_OK)
        {
            throw ("Error in FMOD.");
        }
    }


    //initialize the FMOD system
    void AudioManager::Initialise()
    {   
        FMOD_RESULT result = fmodSystem_->init(512, FMOD_INIT_NORMAL, nullptr);
        CheckFMODResult(result);
        ApplyVolumeSettings();
    }

    //play audio
    FMOD::Channel* AudioManager::PlayAudio(size_t assetid, AudioLayer layer, float volume, bool loop)
    {
        FMOD::Sound* sound; //= audioLoader_.GetAudio(assetid);    //how to get the asset id :(
        FMOD::Channel* channel = nullptr;

        FMOD_RESULT result = fmodSystem_->playSound(sound, nullptr, false, &channel);
        CheckFMODResult(result);

        if (loop)
        {
            sound->setMode(FMOD_LOOP_NORMAL);
        }
        else
        {
            sound->setMode(FMOD_LOOP_OFF);
        }

        //set volume for the channel based on the provided volume or layer volume
        if (volume > 0.0f)
        {
            SetChannelVolume(channel, volume);
        }
        else
        {
            SetChannelVolume(channel, volumeData_.layerVolumes[layer]);
        }

        return channel;
    }

    //stop the audio in a specific channel
    void AudioManager::StopAudio(FMOD::Channel* channel)
    {
        if (channel)
        {
            channel->stop();
        }
    }

    void AudioManager::StopAllAudio()
    {
        FMOD::ChannelGroup* masterChannelGroup;
        fmodSystem_->getMasterChannelGroup(&masterChannelGroup);
        masterChannelGroup->stop();
    }

    //void FadeIn(FMOD::Channel* channel, float duration);
    //void FadeOut(FMOD::Channel* channel, float duration);

    //set the global master volume
    void AudioManager::SetMasterVolume(float volume) { volumeData_.masterVolume = volume; }

    //set volume for specific audio layers
    void AudioManager::SetLayerVolume(AudioLayer layer, float volume) { volumeData_.layerVolumes[layer] = volume; }

    void AudioManager::SetChannelVolume(FMOD::Channel* channel, float volume)
    {
        if (channel)
        {
            channel->setVolume(volume);
        }
    }

    //accessor for volume data
    VolumeData AudioManager::GetVolumeData() const { return volumeData_; }

    //modifier for volume data
    void AudioManager::SetVolumeData(const VolumeData& volumeData) { volumeData_ = volumeData; }

    void ApplyVolumeSettings()
    {
        for (const auto& [layer, volume] : volumeData_.layerVolumes)
        {

        }
    }

} // end of namespace Engine