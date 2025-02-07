-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		DynamicCamera.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Dynamic Camera that lerps to the midpoint a cursor position and player
--@date		05/02/2025

local DynamicCamera = {}
local smoothFactor = 3
local maxDistance = 100

function DynamicCamera:Lerp(a, b, t)
    return a + (b - a) * t
end

function DynamicCamera:InterpolatePosition(playerPos, cursorPos, maxDistance)
    local midpoint = Vector2D((playerPos.x + cursorPos.x) * 0.5, (playerPos.y + cursorPos.y) * 0.5)

    local offset = Vector2D(midpoint.x - playerPos.x, midpoint.y - playerPos.y)
    local distance = LengthVector(offset)

    if distance > maxDistance then
        local scale = maxDistance / distance
        midpoint.x = playerPos.x + offset.x * scale
        midpoint.y = playerPos.y + offset.y * scale
    end

    return midpoint
end

function DynamicCamera:Start(identifier)
    local player = FindObject("Player_Instance")
    local playerTransform = GetTransform(player)
    local transform = GetTransform(identifier)
    transform.position = playerTransform.position
end

function DynamicCamera:Update(identifier)
    if GetGlobalData("GameState") ~= "Running" then
        return
    end

    local player = FindObject("Player_Instance")
    local playerTransform = GetTransform(player)
    local targetPos = DynamicCamera:InterpolatePosition(playerTransform.position, Input:CheckMouseWorldPosition(), maxDistance)
    local transform = GetTransform(identifier)
    transform.position = Vector2D(
        DynamicCamera:Lerp(transform.position.x, targetPos.x, smoothFactor * DeltaTime()),
        DynamicCamera:Lerp(transform.position.y, targetPos.y, smoothFactor * DeltaTime()))
end

function DynamicCamera:Exit(identifier)
end

return DynamicCamera