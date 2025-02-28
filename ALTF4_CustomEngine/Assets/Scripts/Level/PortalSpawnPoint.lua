-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		PortalSpawnPoint.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Handles spawning of player after entering of portal
-- @date		05/02/2025

local PortalSpawnPoint = {}



function PortalSpawnPoint:Start(identifier)
    local data = GetObjectData(identifier)
    if data.id == -1 then 
        Log("Please set portal spawn point id for object: " .. identifier)
    end

    -- Set the next spawn position 
    if GetGlobalData("SpawnID") == data.id then
        local position = GetTransform(identifier).position
        SetGlobalData("SpawnX", position.x)
        SetGlobalData("SpawnY", position.y)
    end
end



function PortalSpawnPoint:Update(identifier)

end

function PortalSpawnPoint:Exit(identifier)

end

return PortalSpawnPoint