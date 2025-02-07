-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		MenuCursor.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the mouse position, acting like a cursor for the main menu
--@date		06/02/2025

local MenuCursor = {}

function MenuCursor:Start(identifier)
	SetCursorVisible(false)
	local transform = GetTransform(identifier)
	local mousePosition = Input:CheckMouseWorldPosition()
	transform.position = mousePosition
end

function MenuCursor:Update(identifier)
	local transform = GetTransform(identifier)
	local mousePosition = Input:CheckMouseWorldPosition()
	transform.position = mousePosition
end

function MenuCursor:Exit(identifier)
	SetCursorVisible(true)
end

return MenuCursor