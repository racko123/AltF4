-- All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		GameManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Manages the game state and properties
--@date		13/01/2025

local GameManager = {}

-----------
-- OTHER --
-----------

function GameManager:UpdateWeaponBehaviour()
    local weapon = FindObject("WeaponLogic")
    local currentWeapon
    if GlobalDataExist("StartingWeapon") == false then
        currentWeapon = "PlayerWeaponA"
    else
        currentWeapon = GetGlobalData("StartingWeapon")
    end
    ChangeBehaviour(weapon, currentWeapon)
end

function GameManager:Start(identifier)
	SetGlobalData("GameState", "Running")
    ProxyResume()

    --if not GlobalDataExist("PlayerHealth") or GetGlobalData("PlayerHealth") == 0 then
    --    SetGlobalData("InitialiseLevel", 0)
    --end

    if not GlobalDataExist("InitialiseLevel") then
        SetGlobalData("InitialiseLevel", 0)
    end

    -- default initialisation
    if GetGlobalData("InitialiseLevel") == 0 then
        SetGlobalData("InitialiseLevel", 1)
        SetGlobalData("PlayerHealth", 3)
        SetGlobalData("PlayerWeapon", 1)
        spawnID = 0
    end 

    -- update weapon behaviour based on global data PlayerWeapon
    GameManager:UpdateWeaponBehaviour()

    -- Set player position if player has gone through portal
    if spawnID ~= 0 then
        local player = FindObject("Player_Instance")
        local transform = GetTransform(player)
        transform.position = spawnPosition
    end
end

function GameManager:Update(identifier)
    -- CHEAT CODES
    if Input:CheckKeyTriggered(KEY_1) then
        SetGlobalData("StartingWeapon", "PlayerWeaponA")
        GameManager:UpdateWeaponBehaviour()
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end

    if Input:CheckKeyTriggered(KEY_2) then
        SetGlobalData("StartingWeapon", "PlayerWeaponB")
        GameManager:UpdateWeaponBehaviour()
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end  

    if Input:CheckKeyTriggered(KEY_3) then
        SetGlobalData("PlayerHealth", 999.0)
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end  

    if Input:CheckKeyTriggered(KEY_4) then
        CallExtern("Room", "SkipRoom", identifier)
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end  

    if Input:CheckKeyTriggered(KEY_5) then
        SetGlobalData("PlayerEnergy", 1.0)
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end

    if Input:CheckKeyTriggered(KEY_6) then
        SetGlobalData("PlayerDamage", 999.0)
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end

    if Input:CheckKeyTriggered(KEY_7) then
        SetGlobalData("PlayerFireSpeed", 10.0)
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    end

    if Input:CheckKeyTriggered(KEY_ESCAPE) then
        if GetGlobalData("GameState") == "Running" then
            SetGlobalData("GameState", "Paused")
            CallExtern("PauseScreen", "OpenPrompt", identifier)
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
            ProxyPause()
        elseif GetGlobalData("GameState") == "Paused" then
            SetGlobalData("GameState", "Running")
            CallExtern("PauseScreen", "ClosePrompt", identifier)
            CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
            ProxyResume()
        end
    end
end

function GameManager:Exit(identifier)
    ProxyResume()
end

return GameManager