--@file		Cursor.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the mouse position, acting like a cursor
--@date		13/01/2024

local Cursor = {}

function Cursor:Start(identifier)
end

function Cursor:Update(identifier)
	local mousePosition = Input:CheckMouseScreenPosition()
	local transform = GetTransform(identifier)
	transform.position = mousePosition
end

function Cursor:Exit(identifier)
end

return Cursor