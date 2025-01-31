-- @file		PlayerController.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief    Player Logic, includes movement and collision
-- @date		24/01/2024

local PlayerController = {}
local initialized = false

-- move function
function PlayerController:Movement(identifier)
    -- load data from data component
    playerData = GetObjectData(identifier)
    local transform = GetTransform(identifier)
    local animation = GetAnimation(identifier)
    local collision = GetCollision(identifier)

    -- direction
    local moveDirection = Vector2D(0, 0)
    
    -- player moving up
    if Input:CheckKeyHeld(KEY_W) then
        moveDirection = moveDirection + Vector2D(0, -1)
    end
    -- player moving down
    if Input:CheckKeyHeld(KEY_S) then
        moveDirection = moveDirection + Vector2D(0, 1)
    end
    -- player moving left
    if Input:CheckKeyHeld(KEY_A) then
        moveDirection = moveDirection + Vector2D(-1, 0)
        transform.scale.x = playerData.scaleX
    end
    -- player moving right
    if Input:CheckKeyHeld(KEY_D) then
        moveDirection = moveDirection + Vector2D(1, 0)
        transform.scale.x = -playerData.scaleX
    end
    
    -- wall collisions
    if collision:IsColliding() then
        local collisionTargets = collision:GetTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 2 then
                local topVector = targetTransform.position - Vector2D(0, targetTransform.scale.y / 2) - transform.position
                local bottomVector = targetTransform.position + Vector2D(0, targetTransform.scale.y / 2) - transform.position
                local rightVector = targetTransform.position + Vector2D(targetTransform.scale.x / 2, 0) - transform.position
                local leftVector = targetTransform.position - Vector2D(targetTransform.scale.x / 2, 0) - transform.position
                
                -- have to abs transform.scale.x since it may get flipped depending on character direction
                local xScale = math.abs(transform.scale.x) / collision.scale.x
                local yScale = transform.scale.y / collision.scale.y

                -- Check horizontal collision
                if DotVector(rightVector, moveDirection) and DotVector(leftVector, moveDirection) then
                    if moveDirection.x > 0 then
                        if transform.position.x < targetTransform.position.x and transform.position.x + xScale > targetTransform.position.x then
                            moveDirection.x = 0
                        end
                    elseif moveDirection.x < 0 then
                        if transform.position.x > targetTransform.position.x and transform.position.x - xScale < targetTransform.position.x then
                            moveDirection.x = 0
                        end
                    end
                end

                -- Check vertical collision
                if DotVector(topVector, moveDirection) and DotVector(bottomVector, moveDirection) then
                    if moveDirection.y > 0 then
                        if transform.position.y < targetTransform.position.y and transform.position.y + yScale > targetTransform.position.y then
                            moveDirection.y = 0
                        end
                    elseif moveDirection.y < 0 then
                        if transform.position.y > targetTransform.position.y and transform.position.y - yScale < targetTransform.position.y then
                            moveDirection.y = 0
                        end
                    end
                end
            end
        end
    end

    -- normalize direction and calculate velocity
    if moveDirection.x ~= 0 or moveDirection.y ~= 0 then
        -- ensure consistent speed in diagonal directions
        moveDirection = NormaliseVector(moveDirection)
        animation.current = "walk"
    else
        moveDirection = Vector2D(0, 0)
        animation.current = "idle"
    end

    transform.position = transform.position + moveDirection * playerData.moveSpeed * DeltaTime()
end

function PlayerController:Collision(identifier)
    local collision = GetCollision(identifier)

    if collision:IsColliding() then
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 3 then
                SetGlobalData("PlayerHealth", GetGlobalData("PlayerHealth") - 1)
            end
        end
    end
    
    if GetGlobalData("PlayerHealth") <= 0 then
        SetGlobalData("GameState", "Dead")
        local animation = GetAnimation(identifier)
        animation.current = "death"
        animation.setToStop = true
    end
end

function PlayerController:Start(identifier)
    SetGlobalData("PlayerHealth", 3)
    SetGlobalData("PlayerWeapon", 1)

    initialized = false
    

end

function PlayerController:Update(identifier)

    -- Set player position if player has gone through portal
    if initialized == false and spawnID ~= 0 then
        initialized = true
        Log("SpawnID: " .. spawnID)
        Log("SpawnPos: " .. spawnPosition.x .. " " .. spawnPosition.y )
        local transform = GetTransform(identifier)
        transform.position = spawnPosition
    end

    

    if GetGlobalData("GameState") == "Dead" then
        local animation = GetAnimation(identifier)
        
        if not animation.isActive then
            CallExternWithParams("SceneManager", "LoadScene", identifier, { sceneName = "Menu" })
        end

        return
    end

    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    if Input:CheckKeyTriggered(KEY_1) then
        SetGlobalData("PlayerWeapon", 1)
        local weapon = FindObject("WeaponLogic")
        ChangeBehaviour(weapon, "PlayerWeaponA")
    end

    if Input:CheckKeyTriggered(KEY_2) then
        SetGlobalData("PlayerWeapon", 2)
        local weapon = FindObject("WeaponLogic")
        ChangeBehaviour(weapon, "PlayerWeaponB")
    end
    
    -- player movement
    PlayerController:Movement(identifier)
    -- player collision
    PlayerController:Collision(identifier)
end

function PlayerController:Exit(identifier)
end

return PlayerController