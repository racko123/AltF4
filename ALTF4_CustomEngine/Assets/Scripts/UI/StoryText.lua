--@file		StoryText.lua
--@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
--@brief    The script for the story text in the cutscene
--@date		06/02/2025

local StoryText = {}

local line2 = "You have decided to enter the dungeon to retrieve it."
local line3 = " However, what dangers awaits...?"
local isLine2 = false
local isLine3 = false

local time = 0

function StoryText:Start(identifier)
	time = 0
	isLine2 = false
	isLine3 = false
end

function StoryText:Update(identifier)

	time = time + DeltaTime()
	if time >= 1.5 and time <= 3 and isLine2 == false then
		isLine2 = true
		local text = GetText(identifier)
		text.content = line2
	end

	if time >= 3 and isLine3 == false then
		isLine3 = true
		local text = GetText(identifier)
		text.content = line3
	end
end

function StoryText:Exit(identifier)
end

return StoryText