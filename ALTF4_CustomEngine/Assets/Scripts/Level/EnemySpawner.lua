local EnemySpawner = {}
EnemyTable = {}

local ActiveSpawner = "Spawner_Active"
local InactiveSpawner = "Spawner_Inactive"


function EnemySpawner:Start(identifier)
    -- Initialize
    EnemyTable[identifier] = 
    {
        spawnCount = 1,
        coolDown = 2,
        currentSpawnTime = 2,
        enemyNames = {},
        enemySpawnIndex = 1,
        activeTextureTime = 0.3,
        currentActiveTextureTime = 0.3,
        active = false
    }

    -- Get data component of spawner
    local spawnerData = GetObjectData(identifier)

    -- Count is the number of types of enemy
    local count = 0
    for key, value in pairs(spawnerData) do
        count = count + 1
    end

    if count == 0 then
        EnemyTable[identifier].spawnCount = 0
        Log("Set the enemy in the spawner at spawner: " .. identifier)
        return
    end

    -- Can set the enemyCount to set the number of enemies the spawner will spawn
    if spawnerData.enemyCount then
        EnemyTable[identifier].spawnCount = spawnerData.enemyCount
        count = count - 1
    end

    -- Save the types of enemies that the spawner can spawn
    for i = 1, #spawnerData.enemies do
        local enemyName = spawnerData.enemies[i]
        -- Log(enemyName)
        table.insert(EnemyTable[identifier].enemyNames, enemyName)
    end

    -- Give enemy count data to Room Script
    local params = {enemyCount = EnemyTable[identifier].spawnCount}

    CallExternWithParams("Room", "InitializeEnemyCount", identifier, params)
end

-- Check if the spawner can spawn enemy already as it has a cooldown
function EnemySpawner:IsSpawnOnCoolDown(identifier)
    local spawnData = EnemyTable[identifier]
    if not spawnData then
        Log("Error: EnemyTable entry for identifier '" .. tostring(identifier) .. "' not found.")
        return false -- or return a default value
    end
    return spawnData.currentSpawnTime <= 0
end


-- The function to spawn the enemy
function EnemySpawner:SpawnEnemy(identifier)
    
    -- Check if the spawner is initialized
    local spawnData = EnemyTable[identifier]
    if not spawnData then
        Log("Error: Spawn data for identifier '" .. tostring(identifier) .. "' not found.")
        return
    end

    -- Choose random enemy from list
    local enemyIndex =  RandomInt(1, #spawnData.enemyNames)
    local enemy = spawnData.enemyNames[enemyIndex]

    -- Spawn the enemy
    local position = GetTransform(identifier).position
    CreateInstanceWithParams(enemy, position, "2:Middleground")

    -- Update Spawn Data
    spawnData.spawnCount = spawnData.spawnCount - 1
    spawnData.currentSpawnTime = spawnData.coolDown
    -- Log("Pos " .. position.x .. " " .. position.y)
    -- Log("identifier " .. identifier)
    --PlayAudioOneShot("SlimeAttack", _G.sfxVolume)
end


function EnemySpawner:Update(identifier)
    local spawnData = EnemyTable[identifier]

    -- Reduce cooldown timer
    if spawnData.currentSpawnTime > 0 then
        spawnData.currentSpawnTime = spawnData.currentSpawnTime - DeltaTime()
    end

    -- Set Texture for active spawn circle
    if spawnData.spawnCount > 0  and spawnData.currentSpawnTime < EnemyTable[identifier].coolDown / 2 then
        SetTexture(identifier, ActiveSpawner)
    end



    -- Spawn the enemy 
    if spawnData.spawnCount > 0 and EnemySpawner:IsSpawnOnCoolDown(identifier) == true then
        PlayAudioOneShot("Slime_Move 1", 0.5)
        EnemySpawner:SpawnEnemy(identifier)
        spawnData.active = true

    end

    if spawnData.active == true then
        spawnData.currentActiveTextureTime = spawnData.currentActiveTextureTime - DeltaTime()
        if spawnData.currentActiveTextureTime <= 0 then 
            spawnData.currentActiveTextureTime = spawnData.activeTextureTime
            spawnData.active = false
            SetTexture(identifier, InactiveSpawner)
            
        end
    end
end

function EnemySpawner:Exit(identifier)
    EnemyTable[identifier] = {}
end

return EnemySpawner