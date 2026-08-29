#pragma once
#include <string>
#include <cstdint>


enum class GameMode : unsigned char
{
    Classic = 0,
    Endless = 1
};

struct RunRecord
{
    std::string  name;
    GameMode     mode = GameMode::Classic;
    int          level = 0;     
    int          elapsedSec = 0;     
    int          score = 0;    
    std::int64_t savedAtUnix = 0;     

    float        playerX = 0.f;
    float        playerY = 0.f;
    float        cameraY = 0.f;
};

struct GraphicChoice
{
    int characterId = 0;
    int backgroundId = 0;
};
