
local spawnCount = 0;


function EnemySpawner:Start(identifier)

    -- Initialize
    EnemyTable[identifier] = 
    {
        spawnCount = 1,
        coolDown = 1,
        currentSpawnTime = 0,
        enemyNames = {},
        enemySpawnIndex = 1
    }

    -- Get data of enemy to be spawned
    local spawnerData = GetObjectData(identifier)
    -- enemyCount , number of enemies
    -- enemy1, enemy2 ... for enemy names

    for i = 1, spawnerData.enemyCount do
        local value = "enemy" .. i
        local enemyName = spawnerData[value]
        table.insert(EnemyTable[identifier].enemyNames, enemyName)
    end

    -- Optional: Override spawnCount if provided
    if spawnerData.spawnCount then
        EnemyTable[identifier].spawnCount = spawnerData.spawnCount
    end

end


function EnemySpawner:IsSpawnOnCoolDown(identifier)
    return EnemyTable[identifier].currentSpawnTime <= 0
end


function EnemySpawner:SpawnEnemy(identifier)
    
    local spawnData = EnemyTable[identifier]
    if not spawnData then
        Log("Error: Spawn data for identifier '" .. tostring(identifier) .. "' not found.")
        return
    end


    if self:IsSpawnOnCoolDown(identifier) == true then
        -- Choose random enemy from list
        local enemyIndex =  RandomInt(1, #spawnData.enemyNames)
        local enemy = spawnData.enemyNames[enemyIndex]

        -- Spawn the enemy
        local position = GetTransform(identifier).position
        CreateInstanceWithParams(enemy, position, "Background")

        -- Update Spawn Data
        spawnData.spawnCount = spawnData.spawnCount - 1
        spawnData.currentSpawnTime = spawnData.coolDown
        Log("Pos " .. position.x .. " " .. position.y)
        Log("identifier " .. identifier)
        --PlayAudioOneShot("SlimeAttack", _G.sfxVolume)

        -- Destroy Object if it has spawned all mosnters
        if spawnData.spawnCount <= 0 then
            DestroyObject(identifier)
        end
    end
end



function EnemySpawner:Update(identifier)
    local spawnData = EnemyTable[identifier]
    if (_G.currentGameState == 1) then
        -- Reduce cooldown timer
        if spawnData.currentSpawnTime > 0 then
            spawnData.currentSpawnTime = spawnData.currentSpawnTime - DeltaTime()
        end


        if spawnData.spawnCount > 0 and self:IsSpawnOnCoolDown() == true then
            self:SpawnEnemy(identifier)
        end
    end
end

function EnemySpawner:Exit(identifier)
    -- Cleanup spawner data
    EnemyTable[identifier] = nil
end

return EnemySpawner