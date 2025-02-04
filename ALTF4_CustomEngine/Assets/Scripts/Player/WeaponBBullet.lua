-- @file		WeaponBBullet.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       
-- @date		24/01/2024

local WeaponBBullet = {}

function WeaponBBullet:Initialise(identifier, params)
    -- set velocity
    local physics = GetPhysics(identifier)
    physics.velocity = params.velocity

    -- start a timer
    local timer = GetTimer(identifier)
    timer.duration = params.duration
    timer:Start()

    -- special multiplier
    local transform = GetTransform(identifier)
    transform.scale = Vector2D(transform.scale.x * params.scale, transform.scale.y * params.scale)

    -- add as a collidable
    AddObjectToLayer(identifier, "MainCollision")
end

function WeaponBBullet:Start(identifier)
end

function WeaponBBullet:Update(identifier)
    local collision = GetCollision(identifier)
    local timer = GetTimer(identifier)

    -- timer runs out
    if not timer:IsActive() then
        DestroyObject(identifier)
        return
    end

    -- bullet hits
    --if collision:IsColliding() then 
    --    local collisionTargets = collision:GetActiveTargets()
    --    for i = 1, #collisionTargets do
    --        local targetTransform = GetTransform(collisionTargets[i])
    --        if targetTransform.tag == 2 then
    --            DestroyObject(identifier)
    --        end
    --    end
    --end
end

function WeaponBBullet:Exit(identifier)
end

return WeaponBBullet