-- @file		WeaponABullet.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       
-- @date		24/01/2024

local WeaponABullet = {}

function WeaponABullet:Initialise(identifier, params)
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

function WeaponABullet:Start(identifier)
end

function WeaponABullet:Update(identifier)
    local collision = GetCollision(identifier)
    local timer = GetTimer(identifier)
    local animation = GetAnimation(identifier)     
    
    -- destroy once impact animation ends
    if animation.current == "impact" then
        if not animation.isActive then  
            DestroyObject(identifier) 
        end
        return
    end

    -- timer runs out
    if not timer:IsActive() then
        animation.current = "impact"
        animation.setToStop = true
        RemoveObjectFromLayer(identifier, "MainCollision")
        local physics = GetPhysics(identifier)
        physics.velocity = Vector2D(0, 0)
        return
    end

    -- bullet hits
    if collision:IsColliding() then 
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag ~= 2 and targetTransform.tag ~= 3 then
                animation.current = "impact"
                animation.setToStop = true
                RemoveObjectFromLayer(identifier, "MainCollision")
                local physics = GetPhysics(identifier)
                physics.velocity = Vector2D(0, 0)
            end
        end
    end
end

function WeaponABullet:Exit(identifier)
end

return WeaponABullet