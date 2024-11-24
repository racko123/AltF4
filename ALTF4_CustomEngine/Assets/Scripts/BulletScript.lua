local BulletScript = {}

-- data map
local DataMap = {}
function BulletScript:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function BulletScript:SetUp(identifier, params)
    local data = BulletScript:GetData(identifier)
    data.duration = params.duration
    data.current = 0
    
    -- render object    
    AddObjectToLayer(identifier, params.layer)

    -- set position
    local transform = GetTransform(identifier)
    transform.position = params.position

    -- set force  
    local force = GetForces(identifier)
    force:AddForce(params.direction, params.speed, params.duration, true)
end

function BulletScript:Start(identifier)
end

function BulletScript:Update(identifier)
    local data = BulletScript:GetData(identifier)
    data.current = data.current + DeltaTime()
    if data.current >= data.duration then
        DestroyObject(identifier)
    end
end

function BulletScript:Exit(identifier)
end

return BulletScript