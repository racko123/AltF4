-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file     VictoryManager.lua
--@author   Hermione See (h.see@digipen.edu)
--@brief    Handles victory scene
--@date     04/02/2025

local VictoryManager = {}

-- shared params
local duration = 0
local timer = 0
local sceneName = ""
local transitioning = false

function VictoryManager:Start(identifier)
    local data = GetObjectData(identifier)
    duration = data["duration"]
    timer = 0
    sceneName = data["sceneName"]
    transitioning = false
end

function VictoryManager:Update(identifier)
    timer = timer + DeltaTime()
    if timer > duration and transitioning == false then
        transitioning = true
        local params = {
            sceneName = sceneName
        }
        CallExternWithParams("SceneManager", "LoadScene", identifier, params)
    end
end

function VictoryManager:Exit(identifier)
end

return VictoryManager