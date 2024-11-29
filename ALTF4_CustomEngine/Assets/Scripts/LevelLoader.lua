local LevelLoader = {}

local fadeIn = false
local isLoading = false
local elapsedTime = 0
local duration = 1
local defaultDuration = 1

local sceneName = ""
_G.fullscreen = 1

function LevelLoader:Start(identifier)
    fadeIn = false
    isLoading = false
    local fader = GetColor(identifier)
    fader.color.alpha = 1
    elapsedTime = 0
    SetCursorVisible(false)
end

function LevelLoader:SetFullscreen()
	if fullscreen == 1 then
		SetWindowed()
		fullscreen = 0
	else
		SetFullscreen()
		fullscreen = 1
	end
end

function LevelLoader:LoadLevel(identifier, table)
	if not isLoading then
        fadeIn = true
		isLoading = true
        elapsedTime = 0
        if table.duration then
            duration = table.duration
        else
            duration = defaultDuration
        end
    	sceneName = table.sceneName
	end
end

function LevelLoader:Update(identifier)
    local transform = GetTransform(identifier)
    transform.position = GetCameraPosition()

    local fader = GetColor(identifier) 
    if fadeIn then
        if elapsedTime < duration then
            elapsedTime = elapsedTime + DeltaTime()
            fader.color.alpha = math.min(fader.color.alpha + DeltaTime() / duration, 1)
            return
        end

        fader.color.alpha = 1
        if isLoading then     
            if sceneName == "Quit" then
                QuitApplication()
            else
            print(sceneName)
                if sceneName == "SampleLevel" then
                playerHealth = 3
                end

                LoadScene(sceneName)
            end
        end
    else
        if elapsedTime < duration then
            elapsedTime = elapsedTime + DeltaTime()
            fader.color.alpha = math.max(fader.color.alpha - DeltaTime() / duration, 0)
            return
        end

        fader.color.alpha = 0
    end
end

function LevelLoader:Exit(identifier)
    SetCursorVisible(true)
end

return LevelLoader