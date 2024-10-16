--------------------------------------------------
-- EXAMPLE OF MYBEHAVIOUR BEHAVIOUR LUA SCRIPT
--------------------------------------------------

-- MyBehaviour class
local MyBehaviour = {}

-- Start Function
function MyBehaviour:Start(identifier)
	local physics = GetPhysics(identifier)
	local force = Vector2D(100.0, 0.0)
	ApplyForce(physics, force)
end

-- Update Function
function MyBehaviour:Update(identifier)
    local transform = GetTransform(identifier)
    local target = FindObject("Player")
    local targetTransform = GetTransform(target)
    local direction = targetTransform.position - transform.position
    local length =  math.sqrt(direction.x * direction.x + direction.y * direction.y)
    local normalisedDirection = direction / length
    transform.position = transform.position + normalisedDirection * 100 * DeltaTime()
end

-- Exit Function
function MyBehaviour:Exit(identifier)
end

-- End of MyBehaviour class
return MyBehaviour