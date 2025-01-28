-- @file		PlayerScript.lua
-- @author  	Ang Jing Ting (a.jingting@digipen.edu)
-- @brief    Player Logic, includes movement and collision
-- @date		24/01/2024

local PlayerScript = {}

-- global parameters
_G.playerHealth = 3

-- shared data
local playerHealthUI = {}
local playerData = {}
local timer = 0

-- move function
function PlayerScript:Movement(identifier)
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
        playerData.transform.scale.x = playerData.scaleX
    end
    -- player moving right
    if Input:CheckKeyHeld(KEY_D) then
        moveDirection = moveDirection + Vector2D(1, 0)
        playerData.transform.scale.x = -playerData.scaleX
    end

    -- normalize direction and calculate velocity
    if moveDirection.x ~= 0 or moveDirection.y ~= 0 then
        moveDirection = NormaliseVector(moveDirection) -- ensure consistent speed in diagonal directions
        playerData.velocity = moveDirection * playerData.moveSpeed
        playerData.animation.current = "walk"
    else
        playerData.velocity = Vector2D(0, 0)
        playerData.animation.current = "idle"
    end

    playerData.transform.position = playerData.transform.position + playerData.velocity * DeltaTime()
end

function PlayerScript:Start(identifier)  
    -- load data from data component
    playerData = GetObjectData(identifier)

    -- set player movespeed
    playerData.moveSpeed = 400
    
    -- set references
    playerData.transform = GetTransform(identifier)
    playerData.animation = GetAnimation(identifier)
	
    -- scale for flipping direction
    playerData.scaleX = playerData.transform.scale.x

    -- -- find images
    -- local health1 = FindObject("HUD_Heart_1")
    -- local health2 = FindObject("HUD_Heart_2")
    -- local health3 = FindObject("HUD_Heart_3")

    -- playerHealthUI.health1 = GetTexture(h1)
    -- playerHealthUI.health2 = GetTexture(h2)
    -- playerHealthUI.health3 = GetTexture(h3)
    -- playerHealthUI.fullHeartImage = "HUD_HeartFull"
    -- playerHealthUI.damagedHeartImage = "HUD_HeartDamaged"
    
end

-- function PlayerScript:TakeDamage(identifier)

-- end


function PlayerScript:Update(identifier)
    PlayerScript:Movement(identifier)
end

function PlayerScript:Exit(identifier)
end

return PlayerScript