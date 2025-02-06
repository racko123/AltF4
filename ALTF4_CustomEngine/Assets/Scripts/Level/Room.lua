-- @file		Room.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Room script that handles clear condition and enemy count
-- @date		05/02/2024

local Room = {}

_G.spawnID = 0
_G.spawnPosition = Vector2D(0, 0)

local enemyCount = 0
local initialized = false
local RoomTable = {}


function Room:InitializeEnemyCount(identifier, table)
    if initialized == false then
        initialized = true
    end
    enemyCount = enemyCount + table.enemyCount
end


function Room:Start(identifier)
    enemyCount = 0
    initialized = false

    RoomTable[identifier] = 
    {
        sceneName = "",
        loadLevel = false
    }
end


function Room:EnemyKilled(identifier)
    enemyCount = enemyCount - 1
end

function Room:SkipRoom(identifier)
    enemyCount = 0
end

function Room:Update(identifier)
    
    -- Check room cleared condition
    if initialized == true and enemyCount <= 0 then
        RoomTable[identifier].loadLevel = true
    end

    -- Room cleared
    if RoomTable[identifier].loadLevel == true and enemyCount <= 0 then
        CallExtern("ObjectiveText", "MoveToNextRoom", identifier)
        CallExtern("ObjectiveUI", "MoveToNextRoom", identifier)
        CallExtern("Doorchain", "ChainOpen", identifier)
        
    end

end

function Room:Exit(identifier)
    RoomTable[identifier] = {}
    enemyCount = 0
    initialized = false
    local loadLevel = false
end

return Room