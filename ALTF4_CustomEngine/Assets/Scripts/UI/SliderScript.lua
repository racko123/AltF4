--@file     SliderScript.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    This script handles the functionality of sliders for adjusting audio volume (BGM and SFX).
--@date     28/01/2025

local Slider = {}

function Slider:Start(identifier)
    local sliderData = GetObjectData(identifier)
    local transform = GetTransform(identifier)

    --retrieving volume levels
    if sliderData.audioType == "music" then
        sliderData.bgmVolume = GetGlobalData("BGMVolume")
        CallExternWithParams("AudioManager", "SetBGMVolume", identifier, { volume = sliderData.bgmVolume })
    elseif sliderData.audioType == "sfx" then
        sliderData.sfxVolume = GetGlobalData("SFXVolume")
        CallExternWithParams("AudioManager", "SetSFXVolume", identifier, { volume = sliderData.sfxVolume })
    end
end

function Slider:AnimateSliderHandle(transform, targetSizeX, targetSizeY, speed)
    transform.scale.x = Slider:Lerp(transform.scale.x, targetSizeX, speed * DeltaTime())
    transform.scale.y = Slider:Lerp(transform.scale.y, targetSizeY, speed * DeltaTime())
end

function Slider:Lerp(current, target, speed)
    local difference = target - current
    if math.abs(difference) < 0.1 then
        return target
    else
        return current + difference * speed
    end
end

--this function will return a value from 0 to 1 depending on the slider
function Slider:Normalise(inputValue, minimumValue, maximumValue)
    return ((inputValue-minimumValue)/(maximumValue-minimumValue))
end

function Slider:Update(identifier)
    local sliderData = GetObjectData(identifier)
    local mousePosition = Input:CheckMouseWorldPosition()
    local transform = GetTransform(identifier)

    local musicSliderBar = FindObject("MusicSliderBar")
    local musicSliderBarTransform = GetTransform(musicSliderBar)
    local musicSliderBarData = GetObjectData(musicSliderBar)

    local sfxSliderBar = FindObject("SFXSliderBar")
    local sfxSliderBarTransform = GetTransform(sfxSliderBar)
    local sfxSliderBarData = GetObjectData(sfxSliderBar)

    -- if mouse is on the music slider bar
    if IsPointInBox(mousePosition, musicSliderBarTransform.position, musicSliderBarTransform.scale) 
    and musicSliderBarData.audioType == "music" and sliderData.audioType == "music" then
        --if mouse interacted with it then adjust volume accordingly
        if Input:CheckMouseButtonTriggered(0) or Input:CheckMouseButtonHeld(0) then
            local clampedX = math.max(
                                        sliderData.minimumXposition, 
                                        math.min(mousePosition.x, sliderData.maximumXposition)
                                     )
            transform.position.x = clampedX

            local bgmVolume = Slider:Normalise(transform.position.x, sliderData.minimumXposition, sliderData.maximumXposition)
            CallExternWithParams("AudioManager", "SetBGMVolume", identifier, { volume = bgmVolume })
            print("BGM volume: " .. bgmVolume)
            sliderData.bgmVolume = bgmVolume
        end

    -- if mouse is on the sfx slider bar
    elseif IsPointInBox(mousePosition, sfxSliderBarTransform.position, sfxSliderBarTransform.scale) 
    and sfxSliderBarData.audioType == "sfx" and sliderData.audioType == "sfx" then
        --if mouse interacted with it then adjust volume accordingly
        if Input:CheckMouseButtonTriggered(0) or Input:CheckMouseButtonHeld(0) then
            local clampedX = math.max(
                                        sliderData.minimumXposition, 
                                        math.min(mousePosition.x, sliderData.maximumXposition)
                                     )
            transform.position.x = clampedX

            local sfxVolume = Slider:Normalise(transform.position.x, sliderData.minimumXposition, sliderData.maximumXposition)
            CallExternWithParams("AudioManager", "SetSFXVolume", identifier, { volume = sfxVolume })
            print("SFX volume: " .. sfxVolume)
            sliderData.sfxVolume = sfxVolume
        end
    end

    -- Handle hover animation (enlarging when hovered)
    if IsPointInInteractableBox(mousePosition, identifier) then
        Slider:AnimateSliderHandle
        (
            transform, 
            sliderData.defaultXdimension * sliderData.hoverScale, 
            sliderData.defaultYdimension * sliderData.hoverScale, 
            sliderData.hoverSpeed
        )
    else
        Slider:AnimateSliderHandle
        (
            transform, 
            sliderData.defaultXdimension, 
            sliderData.defaultYdimension, 
            sliderData.unhoverSpeed
        )
    end
end

function Slider:Exit(identifier)
end

return Slider