-- @file		RangeEnemyBullet.lua
-- @author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
-- @brief       Handles bullet logic for ranged enemy
-- @date		06/02/2025

local RangeEnemyBullet = {}
local RangeEnemyBulletTimer = {}

function RangeEnemyBullet:Initialise(identifier, params)
    -- set velocity
    local physics = GetPhysics(identifier)
    physics.velocity = params.velocity

    -- start a timer
    local timer = GetTimer(identifier)
    timer.duration = params.duration
    timer:Start()

    -- add as a collidable
    AddObjectToLayer(identifier, "MainCollision")
end

function RangeEnemyBullet:Start(identifier)
    RangeEnemyBulletTimer[identifier] = { timer = -2.0 * DeltaTime(), maxTimer = 0.1 }
end

function RangeEnemyBullet:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    if GetGlobalData("PlayerHealth") <= 0 then
        local transform = GetTransform(identifier)
        CreateInstanceWithParams("BeholderBulletImpact", transform.position, "3:Foreground")
        DestroyObject(identifier)
        return
    end

    local collision = GetCollision(identifier)
    local timer = GetTimer(identifier)
    local animation = GetAnimation(identifier)     
    local transform = GetTransform(identifier)

    RangeEnemyBulletTimer[identifier].timer = RangeEnemyBulletTimer[identifier].timer + DeltaTime()
    -- timer runs out
    if not timer:IsActive() then
        local instance = CreateInstanceWithParams("BeholderBulletImpact", transform.position, "3:Foreground")
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2), multiplier = 0.2 })
        DestroyObject(identifier)
        return
    end

    -- bullet hits
    if collision:IsColliding() then 
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 2 then
                if RangeEnemyBulletTimer[identifier].timer > RangeEnemyBulletTimer[identifier].maxTimer then
                    CreateInstanceWithParams("BeholderBulletImpact", transform.position, "3:Foreground")
                    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2), multiplier = 0.2 })
                    RangeEnemyBulletTimer[identifier].timer = 0
                -- spawn in a wall, negate velocity
                elseif RangeEnemyBulletTimer[identifier].timer < 0 then
                    local physics = GetPhysics(identifier)
                    physics.velocity = physics.velocity * -1
                    CreateInstanceWithParams("BeholderBulletImpact", transform.position, "3:Foreground")
                    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2), multiplier = 0.2 })
                    return
                end
            end

            if targetTransform.tag == 0 then
                local instance = CreateInstanceWithParams("BeholderBulletImpact", targetTransform.position, "3:Foreground")
                local instanceTransform = GetTransform(instance)
                instanceTransform.scale = instanceTransform.scale * 2
                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "LightningRod_Impact " .. RandomInt(1, 2) })
                DestroyObject(identifier)
                return
            end
        end
    end
    local physics = GetPhysics(identifier)
    local angle = math.atan2(physics.velocity.y, -physics.velocity.x)
    transform.rotation = angle * (180 / math.pi) -- Convert radians to degrees
    
end

function RangeEnemyBullet:Exit(identifier)
end

return RangeEnemyBullet