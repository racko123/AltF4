local BulletScript = {}

-- data map (unique for each instance)
local DataMap = {}
function BulletScript:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function BulletScript:Initialise(identifier, params)
    -- store unique instance data
    local data = BulletScript:GetData(identifier)
    data.duration = params.duration
    data.current = 0
    
    -- render object    
    AddObjectToLayer(identifier, params.layer)

    -- set position
    local transform = GetTransform(identifier)
    transform.position = params.position

    -- set force  
    --local force = GetForces(identifier)
    --force:AddForce(params.direction, params.speed, params.duration, true)

    -- set physics instead
    local physics = GetPhysics(identifier)
    physics.velocity = params.direction * params.speed
    data.velocityFlag = false
end

function BulletScript:Start(identifier)
end

function BulletScript:Update(identifier)
    local data = BulletScript:GetData(identifier)

    if not (_G.currentGameState == 1) then
        local physics = GetPhysics(identifier)
        if data.velocityFlag == false then
            data.velocityFlag = true
            data.savedVelocity = physics.velocity * 1
            physics.velocity = Vector2D(0, 0)
        end
        return
    end
    
    local anim = GetAnimation(identifier)
    local physics = GetPhysics(identifier)

    if anim.current == "impact" then
        if anim.isActive == false then
            DestroyObject(identifier)
        end

        physics.velocity = Vector2D(0, 0)
        return
    end

    -- update based on instanced data
    data.current = data.current + DeltaTime()
  
    local collision = GetCollision(identifier)

    if data.velocityFlag == true then
        data.velocityFlag = false
        physics.velocity = data.savedVelocity
    end

    -- bullet hits
    if collision:IsColliding() then 
        local collisionTargets = collision:GetTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 0 or targetTransform.tag == 1 then
                PlayAudioOneShot("Electricity_Spark", _G.sfxVolume)
                DestroyObject(identifier)
                --local anim = GetAnimation(identifier)
                --GetTransform(identifier).tag = 86 -- prevent unnecessary collisions
                --anim.current = "impact"
                --anim.setToStop = true
            end

            if targetTransform.tag == 3 then
                --PlayAudioOneShot("Electricity_Spark", _G.sfxVolume * 0.1)
            end
        end
    end

    -- bullet expires
    if data.current >= data.duration then
        PlayAudioOneShot("Electricity_Spark", _G.sfxVolume * 0.1)
        local anim = GetAnimation(identifier)
        GetTransform(identifier).tag = 86 -- prevent unnecessary collisions
        anim.current = "impact"
        anim.setToStop = true
    end
end

function BulletScript:Exit(identifier)
end

return BulletScript