--@file		SceneManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Handles loading of scenes
--@date		13/01/2024

local SceneManager = {}

-----------
-- FADER --
-----------

-- Fading Params
local sceneName = ""    -- string
local fadeDuration      -- number
local fadeTimer         -- number
local isFading          -- boolean
local fadeType          -- boolean
local Fader             -- object

function SceneManager:LoadScene(identifier, table)
    Log("Loading Scene: " .. table.sceneName)
    SetGlobalData("GameState", "Loading")
    sceneName = table.sceneName
    SceneManager:StartFade(true, 1)
end

function SceneManager:StartFade(fadeIn, duration)
    fadeDuration = duration
    fadeType = fadeIn
    isFading = true
    fadeTimer = 0

    local cameraPosition = GetCameraPosition()

    --if Fader then
    --    DestroyObject(Fader)
    --end

    Fader = CreateInstanceWithParams("Fader", cameraPosition, "7:Overlay")
    local faderColor = GetColor(Fader)

    if fadeIn then
        faderColor.color.alpha = 0
    else
        faderColor.color.alpha = 1
    end
end

function SceneManager:Fading()
    if isFading == false or not Fader then
        return
    end

    fadeTimer = fadeTimer + DeltaTime()
    local progress = fadeTimer / fadeDuration

    local faderColor = GetColor(Fader)    
    local faderTransform = GetTransform(Fader)
    
    faderTransform.position = GetCameraPosition()

    if fadeType then
        faderColor.color.alpha = math.min(progress, 1)
    else
        faderColor.color.alpha = math.max(1 - progress, 0)
    end

    if fadeTimer >= fadeDuration then
        isFading = false  

        if sceneName == "Quit" then
            QuitApplication()
        elseif sceneName ~= "" then
            LoadScene(sceneName)
        else
            DestroyObject(Fader)
            Fader = nil
        end
    end
end

-----------
-- OTHER --
-----------

function SceneManager:Start(identifier)
    sceneName = ""
    SceneManager:StartFade(false, 1.0)
end

function SceneManager:Update(identifier)
    SceneManager:Fading()
end

function SceneManager:Exit(identifier)
end

return SceneManager