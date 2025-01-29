--@file		UIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen
--@date		29/01/2024

local UIElement = {}

function UIElement:Start(identifier)
end

function UIElement:Update(identifier)
    local objectData = GetObjectData(identifier)
	local cameraPosition = GetCameraPosition()
	local transform = GetTransform(identifier)
	transform.position = Vector2D(objectData.xPos + cameraPosition.x - 960, objectData.yPos - cameraPosition.y - 540)
end

function UIElement:Exit(identifier)
end

return UIElement