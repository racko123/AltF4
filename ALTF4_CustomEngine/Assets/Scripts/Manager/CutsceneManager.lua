-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file     CutsceneManager.lua
--@author   Hermione See (h.see@digipen.edu)
--@brief    Handles cutscenes
--@date     04/02/2025

local CutsceneManager = {}

local timer             
local currentCutscene   
local fadeDuration
local fadeTimer
local isFading
local fadeType

local transitioning     

local BackgroundObject
local FaderObject
local StoryObject

function CutsceneManager:StartFade(fadeIn, duration)
    fadeDuration = duration
    fadeType = fadeIn
    isFading = true
    fadeTimer = 0

    local faderColor = GetColor(FaderObject)

    if fadeIn then
        faderColor.color.alpha = 0
    else
        faderColor.color.alpha = 1
    end
end

function CutsceneManager:Fading(identifier)
    if isFading == false then
        return
    end

    fadeTimer = fadeTimer + DeltaTime()
    local progress = fadeTimer / fadeDuration

    local faderColor = GetColor(FaderObject)

    if fadeType then
        faderColor.color.alpha = math.min(math.max(progress * 1.2 - 0.2, 0), 1)
    else
        faderColor.color.alpha = math.min(math.max(1 - progress * 1.2 + 0.2, 0), 1)
    end

    if fadeTimer >= fadeDuration then
        isFading = false  

        if fadeType == true then
             CutsceneManager:StartFade(false, 1.0)
             currentCutscene = currentCutscene + 1
             CutsceneManager:UpdateCutscene(identifier)
        end
    end
end

function CutsceneManager:UpdateCutscene(identifier)
    local backgroundTexture = GetTexture(BackgroundObject)
    local storyText = GetText(StoryObject)

    if currentCutscene == 0 then
        storyText.content = "In the dungeon lies a mythical sword named 'Champions Oath'"
        backgroundTexture.texture = "Cutscene_0"
    elseif currentCutscene == 1 then
        storyText.content = "A champion, whose strength is unmatched, delves into the dungeon to obtain the sword"
        backgroundTexture.texture = "Cutscene_1"
    elseif currentCutscene == 2 then
        storyText.content = "10 years goes by... but the champion never returned..."
        backgroundTexture.texture = "Cutscene_2"
    elseif currentCutscene == 3 then
        storyText.content = "The dungeon seemingly consumed the champion and grew in strength."
        backgroundTexture.texture = "Cutscene_3"
    elseif currentCutscene == 4 then
        storyText.content = "Murphy delves into the dungeon with great ambitions. Where will his adventures take him to?"
        backgroundTexture.texture = "Cutscene_4"
    else
        transitioning = true
        storyText.content = ""
        local data = GetObjectData(identifier)
        CallExternWithParams("SceneManager", "LoadScene", identifier, { sceneName = data.sceneName })
    end
end

function CutsceneManager:Start(identifier)
    timer = 0
    currentCutscene = 0
    transitioning = false
    SetCursorVisible(false)

    -- Start function gets called when this object is instanced
    -- These objects below may not be instanced yet
    -- FaderObject = FindObject("Fader")
    -- StoryObject = FindObject("StoryText")
    -- BackgroundObject = FindObject("Background")
end

function CutsceneManager:Update(identifier)
    if not FaderObject or not StoryObject or not BackgroundObject then
        FaderObject = FindObject("Fader")
        StoryObject = FindObject("StoryText")
        BackgroundObject = FindObject("Background")
        CutsceneManager:StartFade(false, 1.0) -- to sync with scene manager
        CutsceneManager:UpdateCutscene()
        return
    end

    local data = GetObjectData(identifier)

    if Input:CheckKeyTriggered(KEY_S) and transitioning == false then
        currentCutscene = 999 -- set to max
        CutsceneManager:UpdateCutscene(identifier)
        CallExternWithParams("AudioManager", "PlaySound", identifier, { soundFile = "Interact" })
    elseif transitioning then
        return
    end
    
    CutsceneManager:Fading(identifier)

    if isFading == false then
        timer = timer + DeltaTime()

        if timer > data.duration then
            timer = 0
            CutsceneManager:StartFade(true, 2.0)
        end
    end
end

function CutsceneManager:Exit(identifier)
    SetCursorVisible(true)
end

return CutsceneManager