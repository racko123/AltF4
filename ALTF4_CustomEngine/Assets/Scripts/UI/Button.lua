--@file     Button.lua
--@author   Ang Zi Hui (a.zihui@digipen.edu)
--@brief    Button
--@date     17/01/2025


local Button = {}

function AnimateButton(transform, targetSizeX, targetSizeY, speed)
    transform.scale.x = lerp(transform.scale.x, targetSizeX, speed)
    transform.scale.y = lerp(transform.scale.y, targetSizeY, speed)
end

--used for interpolation
function lerp(current, target, speed)
    local difference = target - current
    if math.abs(difference) < 0.1 then
        return target
    else
        return current + difference * speed
    end
end

function Button:Start(identifier)
end

function Button:Update(identifier)
    local data = GetObjectData(identifier)
    local mousePosition = Input:CheckMouseWorldPosition()
    local transform = GetTransform(identifier)

    --Mouse Hover
    if IsPointInBox(mousePosition, transform.position, transform.scale) then
        AnimateButton
        (
            transform, 
            data.defaultX * data.hoverScale, 
            data.defaultY * data.hoverScale, 
            data.hoverSpeed
        )

        --Button Triggered
        if Input:CheckMouseButtonTriggered(0) then           
            CallExternWithParams(data.scriptName, data.functionName, identifier, data)
            AnimateButton
            (
                transform, 
                data.defaultX * data.pressedScale, 
                data.defaultY * data.pressedScale, 
                data.pressedSpeed
            )
        end

    else--Mouse no longer hovering
        AnimateButton
        (
            transform, 
            data.defaultX, 
            data.defaultY, 
            data.unhoverSpeed
        )
    end
end

function Button:Exit(identifier)
end

return Button