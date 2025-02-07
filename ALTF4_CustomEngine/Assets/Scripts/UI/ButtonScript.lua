-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file     ButtonScript.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    This file handles button functionality including hover (enlarge), and click (shrink) behaviour for UI interactions.
--@date     17/01/2025

local Button = {}
local ButtonData = {}

Button.currentCooldownTime = 0
Button.cooldownDuration = 3
Button.isClicked = false

function Button:Start(identifier)
    ButtonData[identifier] = { isHovering = false } 
end

function Button:AnimateButton(transform, targetSizeX, targetSizeY, speed)
    transform.scale.x = Button:Lerp(transform.scale.x, targetSizeX, speed * DeltaTime())
    transform.scale.y = Button:Lerp(transform.scale.y, targetSizeY, speed * DeltaTime())
end

--used for interpolation
function Button:Lerp(current, target, speed)
    local difference = target - current
    if math.abs(difference) < 0.1 then
        return target
    else
        return current + difference * speed
    end
end


function Button:Update(identifier)
    local buttonData = GetObjectData(identifier)
    local mousePosition = Input:CheckMouseWorldPosition()
    local transform = GetTransform(identifier)
    buttonData.currentCooldownTime = buttonData.currentCooldownTime

    -- Button cooldown timer
    if Button.currentCooldownTime > 0 then
        Button.currentCooldownTime = Button.currentCooldownTime - DeltaTime()
    end

    --Mouse Hover
    if IsPointInInteractableBox(mousePosition, identifier) then
        Button:AnimateButton
        (
            transform, 
            buttonData.defaultX * buttonData.hoverScale, 
            buttonData.defaultY * buttonData.hoverScale, 
            buttonData.hoverSpeed
        )

        if ButtonData[identifier].isHovering == false then
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Hover" })
            ButtonData[identifier].isHovering = true
        end

        --Button Triggered
        if Input:CheckMouseButtonTriggered(0) and Button.currentCooldownTime <= 0 then
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })

            if buttonData.dataName and buttonData.dataValue then
                SetGlobalData(buttonData.dataName, buttonData.dataValue)
            end

            if buttonData.scriptName and buttonData.functionName then
                CallExternWithParams(buttonData.scriptName, buttonData.functionName, identifier, buttonData)
            end

            --if the button cooldown is over, then can do things
            Button.isClicked = true

            Button:AnimateButton
            (
                transform, 
                buttonData.defaultX * buttonData.pressedScale, 
                buttonData.defaultY * buttonData.pressedScale, 
                buttonData.hoverSpeed
            )

            --reset scale back to normal after trigger animation
            Button:AnimateButton
            (
                transform, 
                buttonData.defaultX, 
                buttonData.defaultY, 
                buttonData.unhoverSpeed
            )

            --then set the button on cooldown
            Button.currentCooldownTime = Button.cooldownDuration
        end

    else--Mouse no longer hovering
        Button:AnimateButton
        (
            transform, 
            buttonData.defaultX, 
            buttonData.defaultY, 
            buttonData.unhoverSpeed
        )
        ButtonData[identifier].isHovering = false
    end

    if Button.isClicked then
        Button.isClicked = false
    end
end

function Button:Exit(identifier)
    ButtonData[identifier] = nil
end

return Button