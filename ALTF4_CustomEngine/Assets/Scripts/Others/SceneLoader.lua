--@file		SceneLoader.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Handles loading of scenes
--@date		13/01/2024

local SceneLoader = {}

---------------
-- FUNCTIONS --
---------------

function SceneLoader:LoadScene(identifier, table)
    if table.sceneName == "Quit" then
        SetGlobalData("GameState", "Quitting")
        QuitApplication()
    else
        SetGlobalData("GameState", "Loading")
        LoadScene(table.sceneName)
    end
end

return SceneLoader