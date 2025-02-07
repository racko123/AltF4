-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		Cursor.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Object will follow the mouse position, acting like a cursor
--@date		13/01/2025

local Cursor = {}

function Cursor:Start(identifier)
	SetCursorVisible(false)
end

function Cursor:Update(identifier)
	local transform = GetTransform(identifier)
	local animation = GetAnimation(identifier)

	if GetGlobalData("GameState") ~= "Running" then
		-- not the most elegant solution but works for now
		transform.position = Vector2D(-10000, -10000)
        return
    end

	local mousePosition = Input:CheckMouseWorldPosition()
	transform.position = mousePosition
	
	if Input:CheckMouseButtonTriggered(0) then
		animation.current = "shoot"
	end

	if not animation.isActive then
		animation.current = "idle"
		animation:Play()
	end
end

function Cursor:Exit(identifier)
	SetCursorVisible(true)
end

return Cursor