--------------------------------------------------
-- EXAMPLE OF MYBEHAVIOUR BEHAVIOUR LUA SCRIPT
--------------------------------------------------

-- MyBehaviour class
local MyBehaviour = {}

-- Local Parameters
local speed = 400
local targetTransform
local transform

-- Start Function
function MyBehaviour:Start(identifier)
    targetTransform = GetTransform(FindObject("Player"))
    transform = GetTransform(identifier)
end

-- Update Function
function MyBehaviour:Update(identifier)
    local direction = targetTransform.position - transform.position
    local length =  math.sqrt(direction.x * direction.x + direction.y * direction.y)
    local normalisedDirection = direction / length
    transform.position = transform.position + normalisedDirection * speed * DeltaTime()
end

-- Exit Function
function MyBehaviour:Exit(identifier)
end

-- End of MyBehaviour class
return MyBehaviour