#pragma once

#include <string>
#include <vector>

struct entityHandler;
struct spriteHandler;

struct LevelEvent {
    float timestamp = 0.0f;
    std::string action;      // Spawns
    std::string target;      // Enemy type
    float x = 0.0f;
    float y = 0.0f;
    float statSpeed = 0.0f;
    int statDamage = 0;
    int statHealth = 0;
    std::string moveType;    
    std::string spriteName;
    int score = 0;

    LevelEvent() = default;
    void spawn(entityHandler& entities, spriteHandler& textures, int count, float spacingX) const;
};

// Loads a single CSV file from an exact path
std::vector<LevelEvent> LoadLevelEvents(const std::string& filePath);
