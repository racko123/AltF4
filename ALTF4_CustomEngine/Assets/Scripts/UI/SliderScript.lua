--@file     SliderScript.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    This file handles slider functionality.
--@date     28/01/2025

local Slider = {}


function Slider:Start(identifier)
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

function Slider:Update(identifier)
	local sliderData = GetObjectData(identifier)
	local mousePosition = Input:CheckMouseWorldPosition()
    local transform = GetTransform(identifier)

    --Mouse Hover
	if IsPointInInteractableBox(mousePosition, identifier) then
        Slider:AnimateSliderHandle
        (
            transform, 
            sliderData.defaultX * sliderData.hoverScale, 
            sliderData.defaultY * sliderData.hoverScale, 
            sliderData.hoverSpeed
        )
        --Mouse Held
		if Input:CheckMouseButtonHeld(0) then
            Slider:AnimateSliderHandle
            (
                transform, 
                sliderData.defaultX * sliderData.pressedScale, 
                sliderData.defaultY * sliderData.pressedScale, 
                sliderData.heldSpeed
            )
            local clampedX = 
            math.max(
                    sliderData.minimumX, --will choose the mouse position unless it goes lesser than the left X of the slider
                    math.min(mousePosition.x, sliderData.maximumX)  --will choose mouse position unless it exceeds the right X of the slider
                    )
            transform.position.x = clampedX  --slider handle's horizontal position follow whatever the outcome of that^ is

            if sliderData.audioType == "music" then
            --adjust music volume using script
            elseif sliderData.audioType == "sfx" then
            --adjust sfx volume using script
            end

		end

    else--Mouse no longer hovering
    Slider:AnimateSliderHandle
    (
        transform, 
        sliderData.defaultX, 
        sliderData.defaultY, 
        sliderData.unhoverSpeed
    )
    end
end

function Slider:Exit(identifier)
end

return Slider