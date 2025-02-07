-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file     SliderScript.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    This script handles the functionality of sliders for adjusting audio volume (BGM and SFX).
--@date     28/01/2025

local Slider = {}
local SliderData = {}

function Slider:Start(identifier)
    local sliderData = GetObjectData(identifier)
    local transform = GetTransform(identifier)
    local value = GetGlobalData(sliderData.dataName)
    SliderData[identifier] = { isHovering = false } 
    transform.position.x = Slider:Denormalise(value, sliderData.minimumXposition, sliderData.maximumXposition)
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
    return (inputValue - minimumValue) / (maximumValue - minimumValue)
end

function Slider:Denormalise(normalizedValue, minimumValue, maximumValue)
    return (normalizedValue * (maximumValue - minimumValue)) + minimumValue
end

function Slider:Update(identifier)
    local sliderData = GetObjectData(identifier)
    local mousePosition = Input:CheckMouseWorldPosition()
    local transform = GetTransform(identifier)

    local sliderBar = FindObject(sliderData.sliderBar)
    local sliderBarTransform = GetTransform(sliderBar)

    -- if mouse is on the music slider bar
    if IsPointInBox(mousePosition, sliderBarTransform.position, sliderBarTransform.scale) then
        --if mouse interacted with it then adjust volume accordingly
        if Input:CheckMouseButtonTriggered(0) then
           CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
        end

        if Input:CheckMouseButtonTriggered(0) or Input:CheckMouseButtonHeld(0) then
            local clampedX = math.max(
                                        sliderData.minimumXposition, 
                                        math.min(mousePosition.x, sliderData.maximumXposition)
                                     )
            transform.position.x = clampedX

            local bgmVolume = Slider:Normalise(transform.position.x, sliderData.minimumXposition, sliderData.maximumXposition)
            CallExternWithParams(sliderData.scriptName, sliderData.functionName, identifier, { volume = bgmVolume })
        end
    end

    -- Handle hover animation (enlarging when hovered)
    if IsPointInInteractableBox(mousePosition, identifier) then
        if SliderData[identifier].isHovering == false then
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Hover" })
            SliderData[identifier].isHovering = true
        end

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
        SliderData[identifier].isHovering = false
    end
end

function Slider:Exit(identifier)
end

return Slider