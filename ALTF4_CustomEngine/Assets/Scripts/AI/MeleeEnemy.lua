-- @file		MeleeEnemy.lua
-- @author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
-- @brief    AI for Melee Enemy
-- @date		16/01/2024
local MeleeEnemy = {}
local EnemyTable = {}

---------------
-- FUNCTIONS --
---------------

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
                    EnemyTable[identifier].collisionflag = 1
                end
            end

        elseif targetTransform then
            local direction = targetTransform.position - transform.position
            local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)

            if length > EnemyTable[identifier].pursuitDistance and EnemyTable[identifier].collisionflag == 0 then
                local normalisedDirection = direction / length
                transform.position = transform.position + normalisedDirection * 100 * DeltaTime()

            elseif EnemyTable[identifier].collisionflag == 1 then

                local oppdirection = direction * -1
                local opplength = math.sqrt(oppdirection.x * oppdirection.x + oppdirection.y * oppdirection.y)
                local normalisedDirection = oppdirection / opplength

                -- Add random rotation within 90 degrees
                local angle = (math.random() - 0.5) * math.pi / 2 -- Random angle between -45 and 45 degrees
                local cosAngle = math.cos(angle)
                local sinAngle = math.sin(angle)

                -- Rotate the normalisedDirection vector
                local rotatedDirection = {
                    x = normalisedDirection.x * cosAngle - normalisedDirection.y * sinAngle,
                    y = normalisedDirection.x * sinAngle + normalisedDirection.y * cosAngle
                }

                -- Move enemy in the randomized direction
                transform.position.x = transform.position.x + rotatedDirection.x * 500 * DeltaTime()
                transform.position.y = transform.position.y + rotatedDirection.y * 500 * DeltaTime()

                -- Stops Enemy from moving in the randomized direction
                if EnemyTable[identifier].timer >= 0.3 then
                    EnemyTable[identifier].collisionflag = 0
                    EnemyTable[identifier].timer = 0
                end

                EnemyTable[identifier].timer = EnemyTable[identifier].timer + DeltaTime()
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
