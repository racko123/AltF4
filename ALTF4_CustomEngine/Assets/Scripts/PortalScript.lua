local PortalScript = {}

local portalTransform
local playerTransform
local minRoomSize
local maxRoomSize

function PortalScript:Initialise(identifier, params)


    -- render object    
    AddObjectToLayer(identifier, params.layer)

    -- set position
    local portalTransform = GetTransform(identifier)
    portalTransform.position = params.position
    playerTransform = GetTransform(params.playerIdentifier)
    local portalScale = portalTransform.scale
    local portalPos = portalTransform.position
    minRoomSize = {
        x = portalPos.x - portalScale.x / 2, 
        y = portalPos.y - portalScale.y / 2}
        maxRoomSize = {
        x = portalPos.x + portalScale.x / 2, 
        y = portalPos.y + portalScale.y / 2}
end


function PortalScript:Start(identifier)
end

function PortalScript:Update(identifier)
    local playerPos = playerTransform.position

    if playerPos.x > minRoomSize.x and playerPos.y > minRoomSize.y and
       playerPos.x < maxRoomSize.x and playerPos.y < maxRoomSize.y then

        if _G.roomCount >= 3 then
            local params = {
                sceneName = "VictoryCutscene",
            }
            CallExternWithParams("LevelLoader", "LoadLevel", identifier, params)
            _G.currentGameState = 3
        else 
            local params = {
                sceneName = "SampleLevel",
                duration = 0.2
            }
            CallExternWithParams("LevelLoader", "LoadLevel", identifier, params) 
        end
    end
end

function PortalScript:Exit(identifier)
end

return PortalScript