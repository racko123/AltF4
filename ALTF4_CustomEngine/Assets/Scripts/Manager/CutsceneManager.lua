--@file     CutsceneManager.lua
--@author   Hermione See (h.see@digipen.edu)
--@brief    Handles cutscenes
--@date     04/02/2025

local CutsceneManager = {}

-- shared params
local duration = 0
local timer = 0
local sceneName = ""
local transitioning = false

function CutsceneManager:Start(identifier)
    local data = GetObjectData(identifier)
    duration = data["duration"]
    timer = 0
    sceneName = data["sceneName"]
    transitioning = false
end

function CutsceneManager:Update(identifier)
    
    -- skip cutscene
    timer = timer + DeltaTime()
    if (Input:CheckKeyTriggered(KEY_S) or timer > duration) and transitioning == false then
        transitioning = true
        local params = {
            sceneName = sceneName
        }
        CallExternWithParams("SceneManager", "LoadScene", identifier, params)
    end
end

function CutsceneManager:Exit(identifier)
end

return CutsceneManager