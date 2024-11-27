local RoomScript = {}


local playerIdentifier = 0
local enemyCount = 0
local enemySpawn = false
local maxEnemyCount = 3
local reset = false
local clear = false
local minRoomSize = {x = 0, y = 0}
local maxRoomSize = {x = 0, y = 0}
local enemies = {"Slime", "Wraith"}

function RoomScript:Start(identifier)
    playerIdentifier = FindObject("Player");

    -- Get room's position and room size
    local transform = GetTransform(identifier)
    local position = transform.position
    local roomSize = transform.scale

    -- Initialize room boundaries
    minRoomSize = {x = position.x - roomSize.x / 2, y = position.y - roomSize.y / 2}
    maxRoomSize = {x = position.x + roomSize.x / 2, y = position.y + roomSize.y / 2}

    local minRoomSizeVec = Vector2D(minRoomSize.x, minRoomSize.y)
    local maxRoomSizeVec = Vector2D(maxRoomSize.x, maxRoomSize.y)

    
    -- Generate enemy count and spawn enemies
    enemyCount = GetRandomInt(maxEnemyCount)
    for i = 1, enemyCount do
        local randomEnemyIndex = GetRandomInt(#enemies)
        local enemy = enemies[randomEnemyIndex]
        local randPos = GetRandomPosition(minRoomSizeVec, maxRoomSizeVec)
        SpawnEnemy(enemy, randPos, "Middleground")
    end
end

function RoomScript:Update(identifier)
    
    local playerTransform = GetTransform(playerIdentifier)
    local playerPos = {x = playerTransform.position.x , y = playerTransform.position.y}

    -- Check if reset is true and if player is inside the room
    if reset 
    and playerPos.x > minRoomSize.x and playerPos.y > minRoomSize.y
    and playerPos.x < maxRoomSize.x and playerPos.y < maxRoomSize.y then
        reset = false
        local minRoomSizeVec = Vector2D(minRoomSize.x, minRoomSize.y)
        local maxRoomSizeVec = Vector2D(maxRoomSize.x, maxRoomSize.y)
        enemyCount = GetRandomInt(maxEnemyCount)
        for i = 1, enemyCount do
            local randomEnemyIndex = GetRandomInt(#enemies)
            local enemy = enemies[randomEnemyIndex]
            local randPos = GetRandomPosition(minRoomSizeVec, maxRoomSizeVec)
            SpawnEnemy(enemy, randPos, "Middleground")
        end
    end

    if Input:CheckKeyTriggered(KEY_G) then
        reset = true
    end
    
    -- Check if player is outside room bounds and set reset to true
    if playerPos.x < minRoomSize.x or playerPos.y < minRoomSize.y or
       playerPos.x > maxRoomSize.x or playerPos.y > maxRoomSize.y then
        reset = true
    end

    -- Check if all enemies are cleared
    if enemyCount <= 0 then
        clear = true
    end

end

function RoomScript:Exit(identifier)
end

return RoomScript