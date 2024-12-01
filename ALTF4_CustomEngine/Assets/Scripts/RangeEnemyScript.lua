local RangeEnemyScript = {}
local datamap = {}
local rangedEnemyData = {}
local timer = 0
local fireTime = 0

function RangeEnemyScript:Start(identifier)
    datamap[identifier] = {health = 3}

    -- set data
    rangedEnemyData.bulletSpeed = 250
    rangedEnemyData.bulletDuration = 3
    rangedEnemyData.bulletPrefab = "Bullet"
end

-- Shoot Function
function RangeEnemyScript:Shoot(identifier)
    local beholderAnim = GetAnimation(identifier)
    GetTransform(identifier).tag = 86 -- prevent unnecessary collisions
    beholderAnim.current = "attack"

    local transform = GetTransform(identifier)
    
    -- create bullet
    local bulletInstance = CreateInstance(rangedEnemyData.bulletPrefab)
    
    -- set trajectory
    local target = FindObject("Player_Instance")
    local targetTransform = GetTransform(target)

    local trajectory = targetTransform.position - transform.position
    local direction = NormaliseVector(trajectory)
    local offset = direction * 45
    -- initialise bullet
    local params = {
         duration = rangedEnemyData.bulletDuration,
         speed = rangedEnemyData.bulletSpeed,
         direction = direction,
         position = transform.position + offset,
         layer = "Foreground"
    }
    CallExternWithParams("BulletScript", "Initialise", bulletInstance, params)
end

-- Function that handles enemy health and damage logic
function RangeEnemyScript:TakeDamage(identifier)
    local collision = GetCollision(identifier)

    timer = timer + DeltaTime()

    if collision:IsColliding() then 
        local collisionTargets = collision:GetTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            --Log("Target: " .. collisionTargets[i])
            --Log("Target Tag: " .. targetTransform.tag)
            if targetTransform.tag == 2 then
                if datamap[identifier]["health"] > 0 and timer >= 0.5 then
                    if godMode then 
                        PlayAudioOneShot("SlimeDamaged", _G.sfxVolume)
                        datamap[identifier]["health"] = 0
                        timer = 0
                    else
                        PlayAudioOneShot("SlimeDamaged", _G.sfxVolume)
                        datamap[identifier]["health"] = datamap[identifier]["health"] - 1
                        timer = 0
                    end
                end
            end
        end
    end

    if datamap[identifier]["health"] <= 0 then
        --local data = DestroyObject(identifier)
        _G.currentEnemyCount = _G.currentEnemyCount - 1

        local beholderAnim = GetAnimation(identifier)
        GetTransform(identifier).tag = 86 -- prevent unnecessary collisions
        beholderAnim.current = "death"
        beholderAnim.setToStop = true
    end

end

function RangeEnemyScript:Update(identifier)
    if not (_G.currentGameState == 1) then
        return
    end

    fireTime = fireTime + DeltaTime()

    local anim = GetAnimation(identifier)
    if anim.current == "death" then
        if anim.isActive == false then
            DestroyObject(identifier)
        end

        return
    end

    local pursuitDistance = 250
    local transform = GetTransform(identifier)
    local target = FindObject("Player_Instance")

    if transform and target then
        local targetTransform = GetTransform(target)

        if targetTransform then
            local direction = targetTransform.position - transform.position
            local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)
            local normalisedDirection = direction / length
            if length > pursuitDistance then
                transform.position = transform.position + normalisedDirection * 100 * DeltaTime()	
            else
                transform.position = transform.position - normalisedDirection * 100 * DeltaTime()	
            end
        end
    else
        Log("No target!")
    end

    if fireTime > 1 then
        RangeEnemyScript:Shoot(identifier)
        fireTime = 0
    end

    RangeEnemyScript:TakeDamage(identifier)
end

function RangeEnemyScript:Exit(identifier)
end

return RangeEnemyScript
