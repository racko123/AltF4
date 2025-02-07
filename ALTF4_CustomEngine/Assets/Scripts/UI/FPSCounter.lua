-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		FPSCounter.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Updates the text the current application framerate
--@date		05/02/2025

local FPSCounter = {}

local fpsEnabled = false

function FPSCounter:Start(identifier)
end

function FPSCounter:Update(identifier)
    if Input:CheckKeyTriggered(KEY_TAB) then
        fpsEnabled = not fpsEnabled
    end

    if fpsEnabled == true then
        local text = GetText(identifier)
        text.content = string.format("FPS: %.2f", FPS())
    else
        local text = GetText(identifier)
        text.content = ""
    end
end

function FPSCounter:Exit(identifier)
end

return FPSCounter