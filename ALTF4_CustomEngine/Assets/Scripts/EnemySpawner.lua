local EnemySpawner = {}
local spawnData = {}

local spawnCount = 0;


function EnemySpawner:Start(identifier)
    -- Initialize instance-specific data
    
    spawnData.spawn = false
    spawnData.coolDown = 1
    spawnData.currentSpawnTime = 0
end

function EnemySpawner:IsSpawnOnCoolDown()
    if spawnData.currentSpawnTime <= 0 then
        return true
    end
    return false
end

function EnemySpawner:SpawnEnemy(identifier, params)
    spawnCount = spawnCount + 1
    spawnData.enemyName = params.enemy
    
    local position = GetTransform(identifier).position
    local enemy = params.enemy
    if (_G.currentGameState == 1) then 
        if EnemySpawner:IsSpawnOnCoolDown() == true then
            CreateInstanceWithParams(enemy, position, "Background")
            spawnCount = spawnCount - 1
            spawnData.spawn = false
            spawnData.currentSpawnTime = spawnData.coolDown
            Log("Pos " .. position.x .. " " .. position.y)
            Log("identifier " .. identifier)
            PlayAudioOneShot("SlimeDamaged", _G.sfxVolume)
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
                PlayAudioOneShot("SlimeDamaged", _G.sfxVolume)
                spawnData.currentSpawnTime = spawnData.coolDown
            end
        end
    end
end

function EnemySpawner:Exit(identifier)
end

return EnemySpawner