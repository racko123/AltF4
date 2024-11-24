local BulletScript = {}

-- data map
local DataMap = {}
function BulletScript:GetData(identifier)
    if not DataMap[identifier] then
        DataMap[identifier] = {}
    end
    return DataMap[identifier]
end

function BulletScript:Start(identifier)
    local data = BulletScript:GetData(identifier)
    data.duration = 3
    data.current = 0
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