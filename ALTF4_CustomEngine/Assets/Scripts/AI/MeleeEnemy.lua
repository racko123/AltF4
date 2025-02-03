-- @file		MeleeEnemy.lua
-- @author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
-- @brief    AI for Melee Enemy
-- @date		16/01/2024
local MeleeEnemy = {}
local EnemyTable = {}

---------------
-- FUNCTIONS --
---------------

function MeleeEnemy:AvoidObstacle(identifier, position, direction)
    -- Normalize the collision normal
    local magnitude = math.sqrt(direction.x ^ 2 + direction.y ^ 2)
    if magnitude == 0 then
        return
    end -- Prevent division by zero
    local normal = {
        x = direction.x / magnitude,
        y = direction.y / magnitude
    }

    -- Calculate the tangent vector for sliding along the wall
    local tangent = {
        x = -normal.y,
        y = normal.x
    }

    -- Use a fixed sliding speed
    local slideSpeed = 100 * DeltaTime()

    -- Move the agent along the tangent
    position.x = position.x + tangent.x * slideSpeed
    position.y = position.y + tangent.y * slideSpeed
end

-- Function For enemy to Path to player
function MeleeEnemy:Pathfinding(identifier)

    local transform = GetTransform(identifier)
    local collision = GetCollision(identifier)
    local target = FindObject("Player_Instance")

    if not transform or not target then
        Log("Missing transform or target!")
        return
    end

    local targetTransform = GetTransform(target)

    if not targetTransform then
        Log("Player position not found!")
        return
    end

    local direction = targetTransform.position - transform.position
    local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)
    local normalisedDirection = direction / length

    -- Check collision state
    if collision:IsColliding() then
        -- Handle obstacle avoidance
        for _, collisionTarget in ipairs(collision:GetTargets()) do
            local obstacleTransform = GetTransform(collisionTarget)
            if obstacleTransform and obstacleTransform.tag == 1 then -- Check obstacle tag
                -- Calculate collision normal from the obstacle's position
                local collisionNormal = {
                    x = transform.position.x - obstacleTransform.position.x,
                    y = transform.position.y - obstacleTransform.position.y
                }
                MeleeEnemy:AvoidObstacle(identifier, transform.position, collisionNormal)
                EnemyTable[identifier].collisionflag = true
                return -- Exit early to avoid pursuit logic during wall-following
            end
        end
    end

    -- If no collision or finished avoiding, pursue the target
    if not collision:IsColliding() then
        EnemyTable[identifier].collisionflag = false
    end

    -- Pursue the target directly
    if not EnemyTable[identifier].collisionflag and length > EnemyTable[identifier].pursuitDistance then
        local moveSpeed = 100 * DeltaTime()
        transform.position.x = transform.position.x + normalisedDirection.x * moveSpeed
        transform.position.y = transform.position.y + normalisedDirection.y * moveSpeed
    end
end

-----------
-- OTHER --
-----------

function MeleeEnemy:Start(identifier)
    CallExternWithParams("DropShadow", "Create", identifier, { scale = Vector2D(50, 20), offset = Vector2D(-5, 30) })

    -- Initialize
    EnemyTable[identifier] = {
        pursuitDistance = 50,
        timer = 0,
        collisionflag = false
    }
end

function MeleeEnemy:Update(identifier)
    MeleeEnemy:Pathfinding(identifier)
end

function MeleeEnemy:Exit(identifier)
end

return MeleeEnemy
