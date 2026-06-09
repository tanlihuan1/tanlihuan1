#pragma once

// Window settings
namespace Window {
    constexpr int WIDTH = 1024;
    constexpr int HEIGHT = 768;
    constexpr int FPS = 60;
    constexpr const char* TITLE = "Roguelike Dungeon";
}

// Game settings
namespace GameSettings {
    constexpr int BASE_ROOMS_PER_FLOOR = 5;
    constexpr int BOSS_FLOOR_INTERVAL = 10;
}

// Battle settings
namespace Battle {
    constexpr float ATTACK_COOLDOWN = 1.0f;
    constexpr int BASE_EXP = 100;
}

// Equipment quality colors (SFML RGB)
namespace QualityColors {
    struct Color {
        int r, g, b;
    };
    
    constexpr Color COMMON = {255, 255, 255};    // White
    constexpr Color UNCOMMON = {0, 255, 0};       // Green
    constexpr Color RARE = {0, 150, 255};         // Blue
    constexpr Color EPIC = {180, 0, 255};         // Purple
    constexpr Color LEGENDARY = {255, 165, 0};    // Orange
}
