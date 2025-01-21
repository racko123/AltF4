--@file		Button.lua
--@author  	
--@brief    
--@date		

local Button = {}

function Button:Start(identifier)
end

function Button:Update(identifier)
    local data = GetObjectData(identifier)
    local mousePosition = Input:CheckMouseWorldPosition()
    local transform = GetTransform(identifier)
  
    if IsPointInBox(mousePosition, transform.position, transform.scale) then
        if Input:CheckMouseButtonTriggered(0) then           
            CallExternWithParams(data.scriptName, data.functionName, identifier, data)
        end

        transform.scale.x = data.defaultX * data.hoverScale
        transform.scale.y = data.defaultY * data.hoverScale
    else 
        transform.scale.x = data.defaultX
        transform.scale.y = data.defaultY
    end
end

function Button:Exit(identifier)
end

return Button