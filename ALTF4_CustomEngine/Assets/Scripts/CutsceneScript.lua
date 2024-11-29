local CutsceneScript = {}

-- shared params
local duration = 0
local timer = 0
local sceneName = ""
local transitioning = false

function CutsceneScript:Start(identifier)
    local data = GetObjectData(identifier)
    duration = data["duration"]
    timer = 0
    sceneName = data["sceneName"]
    transitioning = false
end

function CutsceneScript:Update(identifier)
    timer = timer + DeltaTime()
    if timer > duration and transitioning == false then
        transitioning = true
        local params = {
            sceneName = sceneName
        }
        CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
    end
end

function CutsceneScript:Exit(identifier)
end

return CutsceneScript