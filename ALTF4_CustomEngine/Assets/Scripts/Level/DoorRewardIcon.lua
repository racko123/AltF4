-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		DoorRewardIcon.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Handles the door and portal to the next room
-- @date		26/02/2025

local DoorRewardIcon = {}

function DoorRewardIcon:Initialize(identifier, params)
    SetTexture(params.iconIdentifier, params.weapon)
    local extracted = params.weapon:gsub("HUD_", "") -- Remove "HUD_"
    local weapon = "Player" .. extracted
    SetGlobalData("StartingWeapon", weapon)
end


function DoorRewardIcon:Start(identifier)

end

function DoorRewardIcon:Update(identifier)

end

function DoorRewardIcon:Exit(identifier)

end

return DoorRewardIcon