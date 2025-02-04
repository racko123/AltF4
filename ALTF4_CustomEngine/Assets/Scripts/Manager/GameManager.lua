--@file		GameManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Manages the game state and properties
--@date		13/01/2024

local GameManager = {}

-----------
-- OTHER --
-----------

function GameManager:Start(identifier)
	SetGlobalData("GameState", "Running")
    ProxyResume()

    if not GlobalDataExist("PlayerHealth") or GetGlobalData("PlayerHealth") == 0 then
        SetGlobalData("PlayerHealth", 3)
    end

    
    SetGlobalData("PlayerWeapon", 1)

    -- Set player position if player has gone through portal
    if spawnID ~= 0 then
        local player = FindObject("Player_Instance")
        local transform = GetTransform(player)
        transform.position = spawnPosition
    end
end

function GameManager:Update(identifier)   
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

    if Input:CheckKeyTriggered(KEY_ESCAPE) then
        if GetGlobalData("GameState") == "Running" then
            SetGlobalData("GameState", "Paused")
            CallExtern("PauseScreen", "OpenPrompt", identifier)
            ProxyPause()
        elseif GetGlobalData("GameState") == "Paused" then
            SetGlobalData("GameState", "Running")
            CallExtern("PauseScreen", "ClosePrompt", identifier)
            ProxyResume()
        end
    end
end

function GameManager:Exit(identifier)
    if GlobalDataExist("PlayerHealth") and GetGlobalData("PlayerHealth") == 0 then
        spawnID = 0
    end
    ProxyResume()
end

return GameManager