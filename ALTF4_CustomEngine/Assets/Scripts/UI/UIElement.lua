-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		UIElement.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the screen
--@date		29/01/2025

local UIElement = {}

function UIElement:Start(identifier)
end

function UIElement:Update(identifier)
    local objectData = GetObjectData(identifier)
	local cameraPosition = GetUICameraPosition()
	local transform = GetTransform(identifier)
	transform.position = Vector2D(objectData.xPos + cameraPosition.x, objectData.yPos + cameraPosition.y)
end

function UIElement:Exit(identifier)
end

return UIElement