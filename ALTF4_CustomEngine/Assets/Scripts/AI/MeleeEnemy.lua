-- @file		MeleeEnemy.lua
-- @author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
-- @brief    AI for Melee Enemy
-- @date		16/01/2024
local MeleeEnemy = {}
local EnemyTable = {}

---------------
-- FUNCTIONS --
---------------

function MeleeEnemy:AvoidObstacle(identifier, pos, dir)
    if dir.x > 0 then
        pos.x = pos.x + 100 * DeltaTime()
    elseif dir.x < 0 then
        pos.x = pos.x - 100 * DeltaTime()

    elseif dir.y > 0 then
        pos.y = pos.y + 100 * DeltaTime()
    elseif dir.y < 0 then
        pos.y = pos.y - 100 * DeltaTime()
    end
end

-- Function For enemy to Path to player
function MeleeEnemy:Pathfinding(identifier)

    local transform = GetTransform(identifier)
    local collision = GetCollision(identifier)
    local target = FindObject("Player_Instance")

    if transform and target then
        local targetTransform = GetTransform(target)

        if collision:IsColliding() then
            for i, collisiontarget in ipairs(collision:GetTargets()) do
                local targetCollision = GetTransform(collisiontarget)

                if targetCollision.tag == 1 then
                    MeleeEnemy:AvoidObstacle(identifier, transform.position, direction)
                end
            end

        elseif targetTransform then
            local direction = targetTransform.position - transform.position
            local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)

            if length > EnemyTable[identifier].pursuitDistance and EnemyTable[identifier].collisionflag == 0 then
                local normalisedDirection = direction / length
                transform.position = transform.position + normalisedDirection * 100 * DeltaTime()

            elseif EnemyTable[identifier].collisionflag == 1 then
                print(direction.x)
                print(direction.y)
                MeleeEnemy:AvoidObstacle(identifier, transform.position, direction)
            end

            -- Test statement for collision
            if length < EnemyTable[identifier].pursuitDistance then
                EnemyTable[identifier].collisionflag = 1
            end
        end

    else
        Log("No target!")
    end
end

-----------
-- OTHER --
-----------

function MeleeEnemy:Start(identifier)
    -- Initialize
    EnemyTable[identifier] = {
        collisionflag = 0,
        pursuitDistance = 50,
        timer = 0
    }
end

function MeleeEnemy:Update(identifier)
    MeleeEnemy:Pathfinding(identifier)
end

function MeleeEnemy:Exit(identifier)
end

return MeleeEnemy
