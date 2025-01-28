local Room = {}

local enemyCount = 0
local initialized = false
local RoomTable = {}

function Room:InitializeEnemyCount(identifier, table)
    if initialized == false then
        initialized = true
    end
    enemyCount = enemyCount + table.enemyCount
end


function Room:LoadLevel(identifier, params)
    RoomTable[identifier].loadLevel = true
    RoomTable[identifier].sceneName = params.sceneName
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





function Room:Update(identifier)
    if initialized == true and enemyCount <= 0 then
        Log("Room cleared")
        RoomTable[identifier].loadLevel = true
    end

    if RoomTable[identifier].loadLevel == true then
        Log("Loading new scene")
        LoadScene(RoomTable[identifier].sceneName)
    end
end

function Room:Exit(identifier)
    RoomTable[identifier] = {}
end

return Room