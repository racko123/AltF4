-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		MeleeEnemy.lua
-- @author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
-- @brief       AI for Melee Enemy
-- @date		16/01/2025
local MeleeEnemy = {}
local MeleeEnemyTable = {}

---------------
-- FUNCTIONS --
---------------

-- Updated collision avoidance considering obstacle scale
function MeleeEnemy:AvoidObstacle(identifier, position, obstacleTransform)
    -- Get the obstacle's bounding box and scale
    local obstaclePos = obstacleTransform.position
    local obstacleScale = obstacleTransform.scale

    -- Calculate the closest point on the obstacle's surface (bounding box)
    local closestPoint = {
        x = math.max(obstaclePos.x - obstacleScale.x / 2, math.min(position.x, obstaclePos.x + obstacleScale.x / 2)),
        y = math.max(obstaclePos.y - obstacleScale.y / 2, math.min(position.y, obstaclePos.y + obstacleScale.y / 2))
    }

    -- Calculate the vector from the enemy to the closest point on the obstacle's surface
    local directionToObstacle = {
        x = closestPoint.x - position.x,
        y = closestPoint.y - position.y
    }

    -- Normalize the direction vector
    local magnitude = math.sqrt(directionToObstacle.x ^ 2 + directionToObstacle.y ^ 2)
    if magnitude == 0 then
        return
    end

    local normal = {
        x = directionToObstacle.x / magnitude,
        y = directionToObstacle.y / magnitude
    }

    -- Calculate the tangent vector for sliding along the wall
    local tangent = {
        x = -normal.y,
        y = normal.x
    }

    -- Use a fixed sliding speed
    local slideSpeed = MeleeEnemyTable[identifier].movespeed * DeltaTime()

    -- Move the agent along the tangent
    position.x = position.x + tangent.x * slideSpeed
    position.y = position.y + tangent.y * slideSpeed

    MeleeEnemyTable[identifier].collisionTimer = MeleeEnemyTable[identifier].collisionTimer + DeltaTime()
    if MeleeEnemyTable[identifier].collisionTimer > 0.1 then
        position.x = position.x - normal.x * slideSpeed
        position.y = position.y - normal.y * slideSpeed
        MeleeEnemyTable[identifier].collisionTimer = 0
    end
end

-- Main pathfinding logic (Also contains Bullet collision Logic)
function MeleeEnemy:Pathfinding(identifier)
    local transform = GetTransform(identifier)
    local collision = GetCollision(identifier)
    local animation = GetAnimation(identifier)
    local target = FindObject("Player_Instance")
    MeleeEnemyTable[identifier].attacktimer = MeleeEnemyTable[identifier].attacktimer + DeltaTime()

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
    if animation.current ~= "hurt" and collision:IsColliding() then
        -- Handle obstacle avoidance
        for _, collisionTarget in ipairs(collision:GetActiveTargets()) do
            local obstacleTransform = GetTransform(collisionTarget)

            -- Enemy hits player
            if obstacleTransform.tag == 0 and MeleeEnemyTable[identifier].attacktimer > 1 then
                animation.current = "attack"
                animation.setToStop = true
                animation:Play()
                MeleeEnemyTable[identifier].attacktimer = 0
            end

            -- If Bullet Hits enemy
            if obstacleTransform.tag == 3 then
                -- Logic for bullet hits
                MeleeEnemyTable[identifier].health = MeleeEnemyTable[identifier].health - GetGlobalData("PlayerDamage")
                animation.current = "hurt"
                animation.setToStop = true
                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Slime_Move " .. RandomInt(1, 3) })
            end

            -- If Enemy collides with wall
            if obstacleTransform and obstacleTransform.tag == 2 then -- Check obstacle tag
                -- Now handle the obstacle avoidance with scale
                MeleeEnemy:AvoidObstacle(identifier, transform.position, obstacleTransform)
                MeleeEnemyTable[identifier].collisionFlag = true
                return -- Exit early to avoid pursuit logic during wall-following
            end
        end
    else
        MeleeEnemyTable[identifier].collisionFlag = false
    end

    -- Pursue the target directly
    if not MeleeEnemyTable[identifier].collisionFlag and length > MeleeEnemyTable[identifier].pursuitDistance then
        local moveSpeed = MeleeEnemyTable[identifier].movespeed * DeltaTime()
        transform.position.x = transform.position.x + normalisedDirection.x * moveSpeed
        transform.position.y = transform.position.y + normalisedDirection.y * moveSpeed
    end
end

-----------
-- OTHER --
-----------

function MeleeEnemy:Start(identifier)
    CallExternWithParams("DropShadow", "Create", identifier, {
        scale = Vector2D(50, 20),
        offset = Vector2D(-5, 30),
        follow = true
    })

    AddObjectToLayer(identifier, "MainCollision")

    -- Initialize
    MeleeEnemyTable[identifier] = {
        pursuitDistance = 50,
        collisionTimer = 0,
        collisionFlag = false,
        health = 3,
        attacktimer = 1,
        damage = 1,
        movespeed = 100
    }
end

function MeleeEnemy:Update(identifier)
    local animation = GetAnimation(identifier)
    if (animation.current == "hurt" or animation.current == "attack")  and not animation.isActive then
        animation.current = "walk"
        animation:Play()
    end

    if MeleeEnemyTable[identifier].health <= 0 then
        if not animation.isActive then
            -- Call the enemy killed function
            CallExtern("Room", "EnemyKilled", identifier)
            DestroyObject(identifier)
            return
        end

        if animation.current ~= "death" then
            animation.current = "death"
            animation.setToStop = true
            RemoveObjectFromLayer(identifier, "MainCollision")
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Slime_Death" }) 
        end
        return
    end

    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    MeleeEnemy:Pathfinding(identifier)
end

function MeleeEnemy:Exit(identifier)
end

return MeleeEnemy
