-- my_behaviour.lua

local MyBehaviour = {}

local speed = 300
local targetTransform
local transform

function MyBehaviour:Start(identifier)
    targetTransform = GetTransform(FindObject("Player"))
    transform = GetTransform(identifier)
end

function MyBehaviour:Update(identifier)
    local direction = targetTransform.position - transform.position
    local length =  math.sqrt(direction.x * direction.x + direction.y * direction.y)
    local normalisedDirection = direction / length
    transform.position = transform.position + normalisedDirection * speed * DeltaTime()
end

function MyBehaviour:Exit(identifier)
end

return MyBehaviour