--@file		GameManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Manages the game state and properties
--@date		13/01/2024

local GameManager = {}

-----------
-- OTHER --
-----------

function GameManager:Start(identifier)
	SetGlobalData("GameState", "Default")
end

function GameManager:Update(identifier)
	if Input:CheckKeyTriggered(KEY_ESCAPE) then
		CallExternWithParams("SceneManager", "LoadScene", identifier, { sceneName = "Quit", fadeIn = true, fadeDuration = 2.0 })
	end
end

function GameManager:Exit(identifier)
end

return GameManager