-- All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved.
--@file		CreditsManager.lua
--@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
--@brief    Handles the credits scene
--@date		06/02/2025

local CreditsManager = {}

local creditsIdentifier
local currentImage

function CreditsManager:Right(identifier)
	currentImage = currentImage + 1
	if currentImage >= 3 then
		currentImage = 0
	end
	CreditsManager:UpdateImage(identifier)
end

function CreditsManager:Left(identifier)
	currentImage = currentImage - 1
	if currentImage < 0 then
		currentImage = 2
	end
	CreditsManager:UpdateImage(identifier)
end

function CreditsManager:UpdateImage(identifier)
	local texture = GetTexture(creditsIdentifier)
	if currentImage == 0 then
		texture.texture = "Credits_0"
	elseif currentImage == 1 then
		texture.texture = "Credits_1"
	elseif currentImage == 2 then
		texture.texture = "Credits_2"
	end
end

function CreditsManager:Start(identifier)
	creditsIdentifier = identifier
	currentImage = 0
	CreditsManager:UpdateImage(identifier)
end

function CreditsManager:Update(identifier)
end

function CreditsManager:Exit(identifier)
end

return CreditsManager