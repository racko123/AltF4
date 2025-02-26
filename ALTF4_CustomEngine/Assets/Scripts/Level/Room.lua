-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		Room.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Room script that handles clear condition and enemy count
-- @date		05/02/2025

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
    SetGlobalData("CurrentEnemyCount", enemyCount)
end


function Room:Start(identifier)
    enemyCount = 0
    initialized = false

    RoomTable[identifier] = 
    {
        sceneName = "",
        loadLevel = false
    }
    Log("SceneName: ".. GetCurrentScene() )
    local currentRoom = GetCurrentScene()
    if (currentRoom == "RoomA") then
        SetGlobalData("StartingWeapon", "PlayerWeaponA")
    end


end


function Room:EnemyKilled(identifier)
    enemyCount = enemyCount - 1
    SetGlobalData("CurrentEnemyCount", enemyCount)
end

function Room:SkipRoom(identifier)
    CallExtern("Doorchain", "ChainOpen", identifier)
end

function Room:Update(identifier)
    
    -- Check room cleared condition
    if initialized == true and enemyCount <= 0 and RoomTable[identifier].loadLevel == false then
        RoomTable[identifier].loadLevel = true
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