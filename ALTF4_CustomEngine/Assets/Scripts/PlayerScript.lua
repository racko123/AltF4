local PlayerScript = {}

-- global parameters
_G.playerHealth = 3

-- shared data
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
    
    -- init forces
    for i = 1, #directionMap do
        local direction = directionMap[i]
        playerData.force:AddForce(direction, playerData.moveSpeed, -1, false)
    end
end

function PlayerScript:Takedamage(identifier)
    local collision = GetCollision(identifier)
    timer = timer + DeltaTime()

    if collision:IsColliding() and playerHealth > 0 and timer > 1 then
        print("hit")
        playerHealth = playerHealth - 1
        timer = 0
    end

    if playerHealth <= 0 then
        local params = {
            sceneName = "Menu"
        }
        CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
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
    local offset = direction * transform.scale.x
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
function PlayerScript:MovePlayer()
    local moveDirection = Vector2D(0, 0)

    -- reset all forces
    playerData.force:SetAllForces(false)

    -- Check input and combine directions
    if Input:CheckKeyHeld(KEY_W) then
        moveDirection = moveDirection + Vector2D(0, -1)
    end
    if Input:CheckKeyHeld(KEY_A) then
        moveDirection = moveDirection + Vector2D(-1, 0)
    end
    if Input:CheckKeyHeld(KEY_S) then
        moveDirection = moveDirection + Vector2D(0, 1)
    end
    if Input:CheckKeyHeld(KEY_D) then
        moveDirection = moveDirection + Vector2D(1, 0)
    end

    -- check if there is valid direction mapped
    local directionIndex = GetDirectionIndex(moveDirection)
    if directionIndex then
        -- note that c++ index starts from 0
        playerData.force:SetForce(directionIndex - 1, true)
    end
end

function PlayerScript:Update(identifier)
    -- player movement
    PlayerScript:MovePlayer()

    -- walking sound
	if playerData.physics.velocity.x == 0 and playerData.physics.velocity.y == 0 then
		playerData.audio:Pause()
	else
		playerData.audio:Resume()
		playerData.audio:SetVolume(_G.sfxVolume)
	end
	
	-- play sounds
	if Input:CheckMouseButtonTriggered(0) then
		PlayAudioOneShot(playerData.shootSound, _G.sfxVolume)
		PlayerScript:Shoot(identifier)
	end

    PlayerScript:Takedamage(identifier)
end

function PlayerScript:Exit(identifier)
end

return PlayerScript