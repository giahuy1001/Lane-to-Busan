#pragma once
#include "persistence/PlayerProfile.h"
#include <string>


struct GameSettings
{
    int           volume       = 80;   
    int           musicVolume  = 80;  
    GraphicChoice cosmetic;
};

class SettingsStore
{
public:
    SettingsStore();

    GameSettings load() const;
    void         save(const GameSettings& s) const;

    // Convenience helpers used by UIManager.
    static std::string filePath();
};
