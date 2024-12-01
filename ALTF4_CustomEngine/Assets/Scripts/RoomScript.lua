_G.currentGameState = 0
-- 0 initialising
-- 1 playing
-- 2 paused
-- 3 stopping
_G.currentEnemyCount = 0
_G.roomCount = 0

local RoomScript = {}

local RoomData = {}
local data = {}

local enemies = {"Slime", "Beholder"}

function RoomScript:Start(identifier)
    -- Reset Data
    RoomData = {}
    data = {}
    SpawnInstance = {}
    
    -- Initialize game
    if not (_G.currentGameState == 1) then
        currentGameState = 1
        _G.playerHealth = 3
        roomCount = 0
    end
    
    -- Get data from data component
    data = GetObjectData(identifier)

    -- set data
    RoomData.playerIdentifier = FindObject("Player_Instance")
    RoomData.roomIdentifier = FindObject("Background_Instance")
    RoomData.portalPrefab = data.portalPrefab
    RoomData.portalPos = Vector2D(data.portalPosX, data.portalPosY)

    -- Enemy Spawner
    RoomData.spawnerCount = data.maxSpawner
    RoomData.SpawnInstance = {}
    for i = 1, data.maxSpawner do
        local value = "EnemySpawner_Instance" .. i
        RoomData.SpawnInstance[i] = value
    end

    --RoomData.enemy = data.enemy to set enemy on the data
    RoomData.enemyCount = 0
    RoomData.spawnPortal = false
    RoomData.enemySpawn = false
    RoomData.maxEnemyCount = data["maxEnemy"]
    
    roomCount = roomCount + 1
    RoomData.reset = true
    RoomData.clear = false

    -- Get room's position and room size
    local transform = GetTransform(RoomData.roomIdentifier)
    local position = transform.position
    local roomSize = transform.scale

    -- Initialize room boundaries
    RoomData.minRoomSize = {
        x = position.x - roomSize.x / 2, 
        y = position.y - roomSize.y / 2}
    RoomData.maxRoomSize = {
        x = position.x + roomSize.x / 2,
         y = position.y + roomSize.y / 2}
    RoomData.roomOffset = {x = 50, y = 50}
end

function LogRoomData()
    for key, value in pairs(RoomData) do
        if type(value) == "table" then
            -- If the value is a table, print its contents recursively
            Log(key .. ": " .. tostring(value))
            for subkey, subvalue in pairs(value) do
                Log("  " .. subkey .. ": " .. tostring(subvalue))
            end
        else
            -- Log simple fields
            Log(key .. ": " .. tostring(value))
        end
    end
end

function LogRoomDataFields()
    Log("playerIdentifier: " .. tostring(RoomData.playerIdentifier))
    Log("roomIdentifier: " .. tostring(RoomData.roomIdentifier))
    Log("portalPrefab: " .. tostring(RoomData.portalPrefab))
    Log("portalPosX: " .. tostring(RoomData.portalPos.x))
    Log("portalPosY: " .. tostring(RoomData.portalPos.y))
    Log("maxEnemyCount: " .. tostring(RoomData.maxEnemyCount))
    Log("enemyCount: " .. tostring(RoomData.enemyCount))
    Log("reset: " .. tostring(RoomData.reset))
    Log("clear: " .. tostring(RoomData.clear))
    Log("spawnerCount: " .. tostring( RoomData.spawnerCount))
end

function RoomScript:CreatePortal()
    -- create Portal
    RoomData.spawnPortal = true
    local portalInstance = CreateInstance(RoomData.portalPrefab)
    local params = {
        playerIdentifier = RoomData.playerIdentifier,
        position = Vector2D(RoomData.portalPos.x, RoomData.portalPos.y),
        layer = "Background"
    }
    CallExternWithParams("PortalScript", "Initialise", portalInstance, params)
    PlayAudioOneShot("DoorUnlock", _G.sfxVolume)
end

function RoomScript:SpawnEnemy()
    local minRoomSizeVec = Vector2D(
        RoomData.minRoomSize.x + RoomData.roomOffset.x, 
        RoomData.minRoomSize.y + RoomData.roomOffset.y
    )
    local maxRoomSizeVec = Vector2D(
        RoomData.maxRoomSize.x - RoomData.roomOffset.x, 
        RoomData.maxRoomSize.y - RoomData.roomOffset.y
    )
    for index, name in ipairs(RoomData.SpawnInstance) do
        Log("SpawnInstance[" .. index .. "] = " .. tostring(name))
    end

    -- Generate enemy count and spawn enemies
    RoomData.enemyCount = RandomInt(1, RoomData.maxEnemyCount)
    Log("EnemyCount: " ..  RoomData.enemyCount)
    for i = 1, RoomData.enemyCount do
        -- Choose random enemy
        local randomEnemyIndex = RandomInt(1, #enemies)
        -- Random enemy name
        local enemyName = enemies[randomEnemyIndex]
        -- Get random spawner
        local randomSpawnerIndex = RandomInt(1, RoomData.spawnerCount)
        -- Get the random spawner instance name and idnex
        local spawnerName = RoomData.SpawnInstance[randomSpawnerIndex]
        local spawnerInstance = FindObject(spawnerName)
        local params = {
            enemy = enemyName
        }
        Log("Spawner Instance " .. spawnerInstance)
        CallExternWithParams("EnemySpawner", "SpawnEnemy", spawnerInstance, params)
    end

    currentEnemyCount = RoomData.enemyCount

end

function RoomScript:Update(identifier)
    
    local playerTransform = GetTransform(RoomData.playerIdentifier)
    local playerPos = playerTransform.position * 1

    -- Check if reset is true and if player is inside the room
    if RoomData.reset == true
    and playerPos.x > RoomData.minRoomSize.x and playerPos.y > RoomData.minRoomSize.y
    and playerPos.x < RoomData.maxRoomSize.x and playerPos.y < RoomData.maxRoomSize.y then
        RoomData.reset = false
        RoomScript:SpawnEnemy()
    end
    
    -- Check if player is outside room bounds and set reset to true
    --if playerPos.x < RoomData.minRoomSize.x or playerPos.y < RoomData.minRoomSize.y or
    --    playerPos.x > RoomData.maxRoomSize.x or playerPos.y > RoomData.maxRoomSize.y then
    --    reset = true
    --end

    -- cheat code
    if Input:CheckKeyTriggered(KEY_F1) and RoomData.spawnPortal == false then
        RoomScript:CreatePortal()
    end
    
    if currentEnemyCount == 0 and RoomData.spawnPortal == false then
        RoomScript:CreatePortal()
    end

    -- Check if all enemies are cleared
    if RoomData.enemyCount <= 0 then
        RoomData.clear = true
    end




end

function RoomScript:Exit(identifier)
end

return RoomScript