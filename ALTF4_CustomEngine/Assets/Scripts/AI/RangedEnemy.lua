-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		RangedEnemy.lua
-- @author  	Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
-- @brief       AI for Ranged Enemy
-- @date		02/02/2025
local RangedEnemy = {}
local RangedEnemyTable = {}

---------------
-- FUNCTIONS --
---------------

-- Function for Ranged enemy bullets
function RangedEnemy:Shoot(identifier)
    local animation = GetAnimation(identifier)
    local transform = GetTransform(identifier)
    local target = FindObject("Player_Instance")
    local targetTransform = GetTransform(target)

    local direction = targetTransform.position - transform.position
    local length = math.sqrt(direction.x * direction.x + direction.y * direction.y)
    local normalisedDirection = direction / length

    if RangedEnemyTable[identifier].attacktimer > 2 then
        animation.current = "attack"
        animation.setToStop = true
        animation:Play()
        
        -- create bullet
        local bulletInstance = CreateInstanceWithParams("BeholderBullet", transform.position,
            "3:Foreground")
        CallExternWithParams("RangeEnemyBullet", "Initialise", bulletInstance, {
            velocity = normalisedDirection * 900,
            duration = 5
        })
        RangedEnemyTable[identifier].attacktimer = 0
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Beholder_Shoot " .. RandomInt(1, 2) })
    end

    RangedEnemyTable[identifier].attacktimer = RangedEnemyTable[identifier].attacktimer + DeltaTime()
end

-- Updated collision avoidance considering obstacle scale
function RangedEnemy:AvoidObstacle(identifier, position, obstacleTransform)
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
    local slideSpeed = RangedEnemyTable[identifier].movespeed * DeltaTime()

    -- Move the agent along the tangent
    position.x = position.x + tangent.x * slideSpeed
    position.y = position.y + tangent.y * slideSpeed

    RangedEnemyTable[identifier].collisionTimer = RangedEnemyTable[identifier].collisionTimer + DeltaTime()
    if RangedEnemyTable[identifier].collisionTimer > 0.1 then
        position.x = position.x - normal.x * slideSpeed
        position.y = position.y - normal.y * slideSpeed
        RangedEnemyTable[identifier].collisionTimer = 0
    end
end

-- Main pathfinding logic (Also contains Bullet collision Logic)
function RangedEnemy:Pathfinding(identifier)
    local transform = GetTransform(identifier)
    local collision = GetCollision(identifier)
    local animation = GetAnimation(identifier)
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
    if animation.current ~= "hurt" and collision:IsColliding() then
        -- Handle obstacle avoidance
        for _, collisionTarget in ipairs(collision:GetActiveTargets()) do
            local obstacleTransform = GetTransform(collisionTarget)

            -- If Bullet Hits enemy
            if obstacleTransform.tag == 3 then
                -- Logic for bullet hits
                RangedEnemyTable[identifier].health = 
                    RangedEnemyTable[identifier].health - GetGlobalData("PlayerDamage")
                animation.current = "hurt"
                animation.setToStop = true
                CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Beholder_Hurt" })
            end

            -- If Enemy collides with wall
            if obstacleTransform and obstacleTransform.tag == 2 then -- Check obstacle tag
                -- Now handle the obstacle avoidance with scale
                RangedEnemy:AvoidObstacle(identifier, transform.position, obstacleTransform)
                RangedEnemyTable[identifier].collisionFlag = true
                return -- Exit early to avoid pursuit logic during wall-following
            end
        end
    else
        RangedEnemyTable[identifier].collisionFlag = false
    end

    -- Pursue the target directly
    if not RangedEnemyTable[identifier].collisionFlag and length > RangedEnemyTable[identifier].pursuitDistance then
        local moveSpeed = RangedEnemyTable[identifier].movespeed * DeltaTime()
        transform.position.x = transform.position.x + normalisedDirection.x * moveSpeed
        transform.position.y = transform.position.y + normalisedDirection.y * moveSpeed
    end
end

-----------
-- OTHER --
-----------

function RangedEnemy:Start(identifier)
    CallExternWithParams("DropShadow", "Create", identifier, {
        scale = Vector2D(80, 20),
        offset = Vector2D(-5, 60),
        follow = true
    })

    AddObjectToLayer(identifier, "MainCollision")

    -- Initialize
    RangedEnemyTable[identifier] = {
        pursuitDistance = 50,
        collisionTimer = 0,
        collisionFlag = false,
        health = 5,
        attacktimer = 0,
        damage = 1,
        movespeed = 50
    }
end

function RangedEnemy:Update(identifier)
    local animation = GetAnimation(identifier)
    if (animation.current == "hurt" or animation.current == "attack") and not animation.isActive then
        animation.current = "idlewalk"
        animation:Play()
    end

    if RangedEnemyTable[identifier].health <= 0 then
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
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Beholder_Death" })
        end        
        return  
    end 

    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    RangedEnemy:Shoot(identifier)
    RangedEnemy:Pathfinding(identifier)
end

function RangedEnemy:Exit(identifier)
end

return RangedEnemy
