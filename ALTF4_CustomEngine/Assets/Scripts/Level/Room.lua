local Room = {}

_G.spawnID = 0
_G.spawnPosition = Vector2D(0, 0)

local enemyCount = 0
local initialized = false
local RoomTable = {}


-- to be deleted
local time = 2

function Room:InitializeEnemyCount(identifier, table)
    if initialized == false then
        initialized = true
    end
    enemyCount = enemyCount + table.enemyCount
end


function Room:LoadLevel(identifier, params)
    LoadScene(params.sceneName)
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
        CallExtern("Doorchain", "ChainOpen", identifier)
    end


    -- Test animation to be deleted
    if time > 0 then 
        time = time - DeltaTime()
    elseif time <= 0 and RoomTable[identifier].loadLevel == false then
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