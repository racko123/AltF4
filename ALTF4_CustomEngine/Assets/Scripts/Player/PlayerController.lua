-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
-- @file		PlayerController.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief       Player Logic, includes movement and collision
-- @date		24/01/2025

local PlayerController = {}
local initialized = false
local iFrameTimer = 0

-- move function
function PlayerController:Movement(identifier)
    -- load data from data component
    playerData = GetObjectData(identifier)
    local transform = GetTransform(identifier)
    local animation = GetAnimation(identifier)
    local collision = GetCollision(identifier)
    local audio = GetAudio(identifier)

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
                local topSide = targetTransform.position.y - targetTransform.scale.y / 2
                local bottomSide = targetTransform.position.y + targetTransform.scale.y / 2
                local rightSide = targetTransform.position.x + targetTransform.scale.x / 2
                local leftSide = targetTransform.position.x - targetTransform.scale.x / 2

                local top = topSide - transform.position.y
                local bottom = bottomSide - transform.position.y
                local right = rightSide - transform.position.x
                local left = leftSide - transform.position.x
                
                -- have to abs transform.scale.x since it may get flipped depending on character direction
                local xScale = math.abs(transform.scale.x) * collision.scale.x
                local yScale = transform.scale.y * collision.scale.y

                -- Check horizontal collision
                if right * moveDirection.x >= 0 and left * moveDirection.x >= 0 then
                    if moveDirection.x > 0 then
                        if transform.position.x < targetTransform.position.x and transform.position.x + xScale > leftSide then
                            moveDirection.x = 0
                        end
                    elseif moveDirection.x < 0 then
                        if transform.position.x > targetTransform.position.x and transform.position.x - xScale < rightSide then
                            moveDirection.x = 0
                        end
                    end
                end

                -- Check vertical collision
                if top * moveDirection.y >= 0 and bottom * moveDirection.y >= 0 then
                    if moveDirection.y > 0 then
                        if transform.position.y < targetTransform.position.y and transform.position.y + yScale > topSide then
                            moveDirection.y = 0
                        end
                    elseif moveDirection.y < 0 then
                        if transform.position.y > targetTransform.position.y and transform.position.y - yScale < bottomSide then
                            moveDirection.y = 0
                        end
                    end
                end
            end
        end
    end

    local audio = GetAudio(identifier)

    if animation.current == "idle" or animation.current == "walk" then
        -- normalize direction and calculate velocity
        if moveDirection.x ~= 0 or moveDirection.y ~= 0 then
            -- ensure consistent speed in diagonal directions
            moveDirection = NormaliseVector(moveDirection)
            animation.current = "walk"

            if audio.isPaused then
                audio:Play()
                audio:SetVolume(GetGlobalData("SFXVolume"))
            end
        else
            moveDirection = Vector2D(0, 0)
            animation.current = "idle"
            audio:Pause()
        end
    end

    transform.position = transform.position + moveDirection * playerData.moveSpeed * DeltaTime()
end

function PlayerController:Collision(identifier)
    local collision = GetCollision(identifier)
    local animation = GetAnimation(identifier)
    local currentHealth = GetGlobalData("PlayerHealth")
    iFrameTimer = iFrameTimer + DeltaTime()

    -- invincibility frame
    if animation.current == "hurt" then
        if not animation.isActive then
            animation.current = "idle"
            animation:Play()
        end
        return
    end

    if currentHealth > 0 and collision:IsColliding() then
        local collisionTargets = collision:GetActiveTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if (targetTransform.tag == 3  or targetTransform.tag == 1 or  targetTransform.tag == 4) and iFrameTimer > 1 then
                currentHealth = currentHealth - 1
                SetGlobalData("PlayerHealth", currentHealth)
                if currentHealth > 0 then
                    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Player_Hurt " .. RandomInt(1, 4) })
                else
                    CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Player_Death" })
                end
                animation.current = "hurt"
                animation.setToStop = true
                iFrameTimer = 0;
                return
            end
        end
    elseif currentHealth <= 0 then
        SetGlobalData("GameState", "Dead")   
        animation.current = "death"
        animation.setToStop = true

        local audio = GetAudio(identifier)
        audio:Pause()
    end
end

function PlayerController:Start(identifier)
    initialized = false
    CallExternWithParams("DropShadow", "Create", identifier, { scale = Vector2D(70, 30), offset = Vector2D(0, 65), follow = true })
    
    local audio = GetAudio(identifier)
    audio:Pause()
    audio:SetVolume(GetGlobalData("SFXVolume"))

    -- Set global data for starting weapon
    if GlobalDataExist("StartingWeapon") == false then
        SetGlobalData("StartingWeapon", "PlayerWeaponA")
    end

    local weapon = FindObject("WeaponLogic")
    local currentWeapon = GetGlobalData("StartingWeapon")
    ChangeBehaviour(weapon, currentWeapon)
end


function PlayerController:Update(identifier)    
    if GetGlobalData("GameState") == "Dead" then
        local animation = GetAnimation(identifier)     
        if not animation.isActive then
            CallExternWithParams("SceneManager", "LoadScene", identifier, { sceneName = "GameOver" })
        end
        return
    end
    
    if GetGlobalData("GameState") ~= "Running" then
        local audio = GetAudio(identifier)
        audio:Pause()
        return
    end

    -- Set player position if player has gone through portal
    if initialized == false and GetGlobalData("SpawnID") ~= 0 then
        initialized = true
        local transform = GetTransform(identifier)
        transform.position =  Vector2D(GetGlobalData("SpawnX"), GetGlobalData("SpawnY"))
    end

    -- player movement
    PlayerController:Movement(identifier)
    -- player collision
    PlayerController:Collision(identifier)
end

function PlayerController:Exit(identifier)
end

return PlayerController