local PortalScript = {}

local portalTransform
local playerTransform
local minRoomSize
local maxRoomSize
local transitioning

function PortalScript:Initialise(identifier, params)
    transitioning = false

    -- render object    
    AddObjectToLayer(identifier, params.layer)

    -- set position
    local portalTransform = GetTransform(identifier)
    portalTransform.position = params.position
    playerTransform = GetTransform(params.playerIdentifier)
    local portalScale = portalTransform.scale
    local portalPos = portalTransform.position
    
    local portalBase = CreateInstanceWithParams("Portal_Base",  params.position, params.layer)
    local baseTransform = GetTransform(portalBase)
    baseTransform.position = params.position + Vector2D(0, (portalTransform.scale.y + baseTransform.scale.y) / 2)

    minRoomSize = {
        x = baseTransform.position.x - baseTransform.scale.x / 2, 
        y = baseTransform.position.y - baseTransform.scale.y / 2}
        maxRoomSize = {
        x = baseTransform.position.x + baseTransform.scale.x / 2, 
        y = baseTransform.position.y + baseTransform.scale.y / 2}
end


function PortalScript:Start(identifier)
end

function PortalScript:Update(identifier)
    local playerPos = playerTransform.position

    if transitioning == false then
        if playerPos.x > minRoomSize.x and playerPos.y > minRoomSize.y and 
            playerPos.x < maxRoomSize.x and playerPos.y < maxRoomSize.y then

            transitioning = true

            if _G.roomCount >= 3 then
                local params = {
                    sceneName = "VictoryCutscene",
                }
                CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
                _G.currentGameState = 3
                PlayAudioOneShot("ChestOpen", _G.sfxVolume)
            else 
                local params = {
                    sceneName = "SampleLevel",
                    duration = 0.2
                }
                CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
                PlayAudioOneShot("ChestOpen", _G.sfxVolume)
            end
        end
    end
end

function PortalScript:Exit(identifier)
end

return PortalScript