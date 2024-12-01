local PlayerScript = {}

-- global parameters
_G.playerHealth = 3
_G.godMode = false

-- shared data
local playerHealthUI = {}
local playerData = {}
local timer = 0

-- map for the 8 directions
local directionMap = {
    Vector2D(0, -1),  -- 1: Up
    Vector2D(-1, 0),  -- 2: Left
    Vector2D(0, 1),   -- 3: Down
    Vector2D(1, 0),   -- 4: Right
    Vector2D(1, -1),  -- 5: Up-Right
    Vector2D(-1, 1),  -- 6: Down-Left
    Vector2D(-1, -1), -- 7: Up-Left
    Vector2D(1, 1),   -- 8: Down-Right
}

-- get mapping
function GetDirectionIndex(direction)
    for index, vector in ipairs(directionMap) do
        if vector.x == direction.x and vector.y == direction.y then
            return index
        end
    end
    return nil
end

function PlayerScript:Start(identifier)  
    -- load data from data component
    local data = GetObjectData(identifier)
    
    -- set data
    playerData.moveSpeed = data.moveSpeed
    playerData.shootSound = data.shootSound
    playerData.bulletSpeed = data.bulletSpeed
    playerData.bulletDuration = data.bulletDuration
    playerData.bulletPrefab = data.bulletPrefab
 
    -- set references
    playerData.force = GetForces(identifier)
    playerData.transform = GetTransform(identifier)
    playerData.audio = GetAudio(identifier)
    playerData.physics = GetPhysics(identifier)
    playerData.animation = GetAnimation(identifier)
	
    -- scale for flipping direction
    playerData.scaleX = playerData.transform.scale.x

    -- find images
    local h1 = FindObject("HUD_Heart_1")
    local h2 = FindObject("HUD_Heart_2")
    local h3 = FindObject("HUD_Heart_3")

    playerHealthUI.health1 = GetTexture(h1)
    playerHealthUI.health2 = GetTexture(h2)
    playerHealthUI.health3 = GetTexture(h3)
    playerHealthUI.fullHeartImage = "HUD_HeartFull"
    playerHealthUI.damagedHeartImage = "HUD_HeartDamaged"
    
    -- init forces
    for i = 1, #directionMap do
        local direction = directionMap[i]
        playerData.force:AddForce(direction, playerData.moveSpeed, -1, false)
    end
end

function PlayerScript:TakeDamage(identifier)
    local collision = GetCollision(identifier)
    timer = timer + DeltaTime()

    if collision:IsColliding() then
        local collisionTargets = collision:GetTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 1 or targetTransform.tag == 2 then
                if playerHealth > 0 and timer > 1 then
                    if not godMode then
                    playerHealth = playerHealth - 1
                    PlayAudioOneShot("PlayerDamaged", _G.sfxVolume)
                    timer = 0
                    end
                end
            end
        end      
    end
    
    if playerHealth <= 0 then
        playerData.animation.current = "death"
        playerData.animation.setToStop = true  
        _G.currentGameState = 3
    end

end

-- Shoot Function
function PlayerScript:Shoot(identifier)
    local transform = GetTransform(identifier)
    
    -- create bullet
    local bulletInstance = CreateInstance(playerData.bulletPrefab)
    
    -- set trajectory
    local mousePos = Input:CheckMouseWorldPosition()
    local trajectory = mousePos - transform.position
    local direction = NormaliseVector(trajectory)
    local offset = direction * 40
    -- initialise bullet
    local params = {
         duration = playerData.bulletDuration,
         speed = playerData.bulletSpeed,
         direction = direction,
         position = transform.position + offset,
         layer = "Foreground"
    }
    CallExternWithParams("BulletScript", "Initialise", bulletInstance, params)
end

-- move function
function PlayerScript:MovePlayer(identifier)
    local moveDirection = Vector2D(0, 0)

    -- reset all forces
    playerData.force:SetAllForces(false)

    -- Check input and combine directions
    if Input:CheckKeyHeld(KEY_W) then
        moveDirection = moveDirection + Vector2D(0, -1)
    end
    if Input:CheckKeyHeld(KEY_A) then
        moveDirection = moveDirection + Vector2D(-1, 0)
        playerData.transform.scale.x = playerData.scaleX
    end
    if Input:CheckKeyHeld(KEY_S) then
        moveDirection = moveDirection + Vector2D(0, 1)
    end
    if Input:CheckKeyHeld(KEY_D) then
        moveDirection = moveDirection + Vector2D(1, 0)
        playerData.transform.scale.x = -playerData.scaleX
    end

    local collision = GetCollision(identifier)
    if collision:IsColliding() then
        local collisionTargets = collision:GetTargets()
        for i = 1, #collisionTargets do
            local targetTransform = GetTransform(collisionTargets[i])
            if targetTransform.tag == 3 then
                local playerPos = playerData.transform.position
                local targetPos = targetTransform.position

                if moveDirection.x > 0 and playerPos.x < targetPos.x then
                    moveDirection.x = 0 -- Stop movement to the right
                elseif moveDirection.x < 0 and playerPos.x > targetPos.x then
                    moveDirection.x = 0 -- Stop movement to the left
                end
            elseif targetTransform.tag == 4 then
                local playerPos = playerData.transform.position
                local targetPos = targetTransform.position

                if moveDirection.y > 0 and playerPos.y < targetPos.y then
                    moveDirection.y = 0 -- Stop movement downward
                elseif moveDirection.y < 0 and playerPos.y > targetPos.y then
                    moveDirection.y = 0 -- Stop movement upward
                end
            end
        end      
    end


    -- check if there is valid direction mapped
    local directionIndex = GetDirectionIndex(moveDirection)
    if directionIndex then
        -- note that c++ index starts from 0
        playerData.force:SetForce(directionIndex - 1, true)
        playerData.animation.current = "walk"
    else
        playerData.animation.current = "idle"
    end
end

function PlayerScript:Update(identifier)

    -- God Mode cheat code
    if Input:CheckKeyTriggered(KEY_F2) then
        PlayAudioOneShot("PickUpSound", _G.sfxVolume)
        godMode = not godMode
    end

    -- Victory screen cheat
    if Input:CheckKeyTriggered(KEY_F3) then
            local params = {
            sceneName = "VictoryCutscene"
        }
        CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
        _G.currentGameState = 3
    end

    -- player health UI
    if playerHealth == 3 then
        playerHealthUI.health1.texture = playerHealthUI.fullHeartImage
        playerHealthUI.health2.texture = playerHealthUI.fullHeartImage
        playerHealthUI.health3.texture = playerHealthUI.fullHeartImage
    elseif playerHealth == 2 then
        playerHealthUI.health1.texture = playerHealthUI.fullHeartImage
        playerHealthUI.health2.texture = playerHealthUI.fullHeartImage
        playerHealthUI.health3.texture = playerHealthUI.damagedHeartImage
    elseif playerHealth == 1 then
        playerHealthUI.health1.texture = playerHealthUI.fullHeartImage
        playerHealthUI.health2.texture = playerHealthUI.damagedHeartImage
        playerHealthUI.health3.texture = playerHealthUI.damagedHeartImage
    else
        playerHealthUI.health1.texture = playerHealthUI.damagedHeartImage
        playerHealthUI.health2.texture = playerHealthUI.damagedHeartImage
        playerHealthUI.health3.texture = playerHealthUI.damagedHeartImage
    end

    -- play the death animation
    -- during this stage, it cannot be paused anyway
    if playerData.animation.current == "death" and playerData.animation.isActive == false then
        local params = {
            sceneName = "GameOver",
        }
        CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
        return
    end

    -- walking sound
	if playerData.physics.velocity.x == 0 and playerData.physics.velocity.y == 0 then
		playerData.audio:Pause()
	else
		playerData.audio:Resume()
		playerData.audio:SetVolume(_G.sfxVolume)
	end

    if not (_G.currentGameState == 1) then
        playerData.force:SetAllForces(false)
        
        if not (playerData.animation.current == "death") then
	playerData.animation.current = "idle"
        end
        return
    end

    -- player movement
    PlayerScript:MovePlayer(identifier)
	
	-- play sounds
	if Input:CheckMouseButtonTriggered(0) then
		PlayAudioOneShot(playerData.shootSound, _G.sfxVolume)
		PlayerScript:Shoot(identifier)
	end

    PlayerScript:TakeDamage(identifier)
end

function PlayerScript:Exit(identifier)
end

return PlayerScript