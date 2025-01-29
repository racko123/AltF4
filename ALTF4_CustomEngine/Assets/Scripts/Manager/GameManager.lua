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
end

function GameManager:Update(identifier)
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
    ProxyResume()
end

return GameManager