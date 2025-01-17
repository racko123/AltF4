
local spawnCount = 0;


function EnemySpawner:Start(identifier)

    -- If the identifier exists in EnemyTable, increment the spawn count
    if EnemyTable[identifier] then
        EnemyTable[identifier].spawn = EnemyTable[identifier].spawn + 1

    -- If the identifier does not exist, initialize it with default values
    else
        
        EnemyTable[identifier] = 
        {
            spawnCount = 0,
            coolDown = 1,
            currentSpawnTime = 0,
            enemyNames = {},
            enemySpawnIndex = 1
        }
    end
end


function EnemySpawner:IsSpawnOnCoolDown(identifier)
    if EnemyTable[identifier].currentSpawnTime <= 0 then
        return true
    end
    return false
end


function EnemySpawner:SpawnEnemy(identifier, params)

    -- Ensure the identifier exists in the EnemyTable
    local spawnData = EnemyTable[identifier]
    if not spawnData then
        Log("Error: Identifier " .. identifier .. " does not exist in EnemyTable.")
        return
    end

    -- Increment the spawn count
    spawnData.spawnCount = (spawnData.spawnCount or 0) + 1
    
    local position = GetTransform(identifier).position
    
    local enemy = params.enemy
    insert(EnemyTable[identifier].enemyNames, enemy)

    if (_G.currentGameState == 1) then 
        if EnemySpawner:IsSpawnOnCoolDown(identifier) == true then
            CreateInstanceWithParams(enemy, position, "Background")
             spawnData.spawnCount = spawnData.spawnCount - 1
            spawnData.currentSpawnTime = spawnData.coolDown
            Log("Pos " .. position.x .. " " .. position.y)
            Log("identifier " .. identifier)
            PlayAudioOneShot("SlimeAttack", _G.sfxVolume)
        end
    end
end



function EnemySpawner:Update(identifier)
    if (_G.currentGameState == 1) then
        if spawnData.currentSpawnTime > 0 then 
            spawnData.currentSpawnTime = spawnData.currentSpawnTime - DeltaTime()    
        end

        if spawnCount > 0 then
            if EnemySpawner:IsSpawnOnCoolDown() == true then
                spawnCount = spawnCount - 1
                spawnData.spawn = false
                local position = GetTransform(identifier).position
                local enemy = spawnData.enemyName
                Log("Pos " .. position.x .. " " .. position.y)
                Log("identifier " .. identifier)
                CreateInstanceWithParams(enemy, position, "Background")
                PlayAudioOneShot("SlimeAttack", _G.sfxVolume)
                spawnData.currentSpawnTime = spawnData.coolDown
            end
        end
    end
end

function EnemySpawner:Exit(identifier)
end

return EnemySpawner