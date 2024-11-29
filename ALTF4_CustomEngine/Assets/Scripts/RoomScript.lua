local RoomScript = {}

local RoomData = {}
local data = {}

local enemies = {"Slime"}

function RoomScript:Start(identifier)
    -- Reset Data
    RoomData = {}
    data = {}
    
    -- Get data from data component
    data = GetObjectData(identifier)

    -- set data
    if data.playerID ~= nil and data.roomID ~= nil then
    RoomData.playerIdentifier = math.floor(tonumber(data.playerID))
    RoomData.roomIdentifier = math.floor(tonumber(data.roomID))
    end
    RoomData.portalPrefab = data.portalPrefab
    RoomData.portalPos = {x = data.portalPosX, y = data.portalPosY}

    --RoomData.enemy = data.enemy to set enemy on the data
    RoomData.enemyCount = 0
    RoomData.enemySpawn = false
    RoomData.maxEnemyCount = math.floor(tonumber(data.maxEnemy))
    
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
end

function RoomScript:Update(identifier)
    
    if RoomData.playerIdentifier ~= nil then
        local playerTransform = GetTransform(RoomData.playerIdentifier)
        local playerPos = {x = playerTransform.position.x , y = playerTransform.position.y}

    -- Check if reset is true and if player is inside the room
    if reset 
    and playerPos.x > minRoomSize.x and playerPos.y > minRoomSize.y
    and playerPos.x < maxRoomSize.x and playerPos.y < maxRoomSize.y then
        reset = false
        local minRoomSizeVec = Vector2D(minRoomSize.x + roomOffset.x, minRoomSize.y + roomOffset.y)
        local maxRoomSizeVec = Vector2D(maxRoomSize.x - roomOffset.x, maxRoomSize.y - roomOffset.y)
        -- Generate enemy count and spawn enemies
        enemyCount = RandomInt(1, maxEnemyCount)
        for i = 1, enemyCount do
            local randomEnemyIndex = RandomInt(1, #enemies)
            local enemy = enemies[randomEnemyIndex]
            local randPos = RandomVector2D(minRoomSizeVec, maxRoomSizeVec)
            CreateInstanceWithParams(enemy, randPos, "Middleground")
        end
    end




end

function RoomScript:Exit(identifier)
end

return RoomScript