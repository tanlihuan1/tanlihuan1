#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include "Player.hpp"
#include "Skills.hpp"

struct GameSaveData {
    // Player basic info
    int level;
    int exp;
    int expToNextLevel;
    int floor;
    int gold;
    int gems;
    int souls;
    
    // Attributes
    Attributes attributes;
    
    // Equipment
    struct EquipmentData {
        std::string id;
        std::string name;
        int slot;
        int quality;
        int level;
        int floorDropped;
    };
    std::vector<EquipmentData> equipment;
    
    // Skills
    struct SkillData {
        std::string id;
        std::string name;
        std::string description;
        float cooldown;
        float damageMultiplier;
    };
    std::vector<SkillData> skills;
};

class SaveSystem {
public:
    static SaveSystem& getInstance();
    
    // Save game
    bool saveGame(const Player& player, const std::string& slot = "save1.dat");
    
    // Load game
    bool loadGame(Player& player, const std::string& slot = "save1.dat");
    
    // Check if save exists
    bool hasSave(const std::string& slot = "save1.dat") const;
    
    // Delete save
    bool deleteSave(const std::string& slot = "save1.dat");
    
    // Get save info
    std::string getSaveInfo(const std::string& slot = "save1.dat") const;
    
    // List all saves
    std::vector<std::string> listSaves() const;
    
private:
    SaveSystem() = default;
    
    // Convert player to save data
    GameSaveData playerToData(const Player& player) const;
    
    // Convert save data to player
    void dataToPlayer(const GameSaveData& data, Player& player) const;
    
    // Save directory
    const std::string saveDirectory = "saves/";
};
