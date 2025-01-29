local Room = {}

local enemyCount = 0
local initialized = false
local RoomTable = {}

local time = 2

function Room:InitializeEnemyCount(identifier, table)
    if initialized == false then
        initialized = true
    end
    enemyCount = enemyCount + table.enemyCount
end


function Room:LoadLevel(identifier, params)
    RoomTable[identifier].loadLevel = true
    RoomTable[identifier].sceneName = params.sceneName
    LoadScene(RoomTable[identifier].sceneName)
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

    -- Test animation
    if type(RoomTable[identifier]) == "table" then
        if time > 0 then 
            time = time - DeltaTime()
        elseif time <= 0 and RoomTable[identifier].loadLevel == false then
            RoomTable[identifier].loadLevel = true
            CallExternWithParams("Doorchain", "ChainOpen", identifier)
        end
    else
        print("Warning: RoomTable[identifier] is not a table!", identifier, RoomTable[identifier])
    end


end

function Room:Exit(identifier)
    RoomTable[identifier] = {}
end

return Room