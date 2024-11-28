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
    local physics = GetPhysics(identifier)
    physics.velocity = params.direction * params.speed
    Log("Speed: " .. physics.velocity.x .. ", " .. physics.velocity.y)
end

function BulletScript:Start(identifier)
end

function BulletScript:Update(identifier)
    -- update based on instanced data
    local data = BulletScript:GetData(identifier)
    data.current = data.current + DeltaTime()

    local physics = GetPhysics(identifier)
    Log("Speed: " .. physics.velocity.x .. ", " .. physics.velocity.y)
    -- bullet expires
    if data.current >= data.duration then
        DestroyObject(identifier)
    end
end

function BulletScript:Exit(identifier)
end

return BulletScript