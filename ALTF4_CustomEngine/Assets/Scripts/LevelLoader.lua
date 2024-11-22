local LevelLoader = {}

function LevelLoader:Start(identifier)
end

function LevelLoader:Update(identifier)
    if Input:CheckKeyTriggered(KEY_1) then
        LoadScene("DefaultLevel")
    elseif Input:CheckKeyTriggered(KEY_2) then
        LoadScene("SampleLevel")
    end
end

function LevelLoader:Exit(identifier)
end

return LevelLoader