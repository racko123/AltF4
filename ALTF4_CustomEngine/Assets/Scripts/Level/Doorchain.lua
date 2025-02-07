-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		Doorchain.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Handles the animation for the doorchain that unlocks the door
-- @date		05/02/2025


local Doorchain = {}

local open = false
local dooropen = false

function Doorchain:Start(identifier)
    dooropen = false
    open = false
end


-- The function to open the door
function Doorchain:ChainOpen(identifier)
    open = true
end


function Doorchain:Update(identifier)

    local animation = GetAnimation(identifier)

    if open == true then
        local data = GetObjectData(identifier)
        if data.permanentLock == "false" then
            animation.current = "open"
        end
    end

    -- Destroy object when open animation is done
    if animation.isActive == false then
        if dooropen == false then
            dooropen = true
            CallExtern("DoorPortal", "OpenDoor", identifier)
        end
        -- Destroy the chain object
        DestroyObject(identifier)
    end
end

function Doorchain:Exit(identifier)
    dooropen = false
    open = false
end

return Doorchain