local LevelLoader = {}

local isLoading = false
local elapsedTime = 0
local duration = 1.5
local sceneName = ""

function LevelLoader:Start(identifier)
    isLoading = false
    local fader = GetColor(identifier)
    fader.color.alpha = 0
end

function LevelLoader:LoadLevel(identifier, table)
	if not isLoading then
		isLoading = true
    	sceneName = table.sceneName
	end
end

function LevelLoader:Update(identifier)
    local transform = GetTransform(identifier)
    transform.position = GetCameraPosition()

    if isLoading then
        local fader = GetColor(identifier) 
        if elapsedTime < duration then
            elapsedTime = elapsedTime + DeltaTime()
            fader.color.alpha = math.min(fader.color.alpha + DeltaTime() / duration, 1)
            return
        end
        fader.color.alpha = 1

        if sceneName == "Quit" then
            QuitApplication()
        else
            LoadScene(sceneName)
        end

        isLoading = false
        elapsedTime = 0
    end
end

function LevelLoader:Exit(identifier)
end

return LevelLoader