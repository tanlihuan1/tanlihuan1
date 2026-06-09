#pragma once

#include <string>
#include <vector>
#include <map>
#include <random>
#include <SFML/Graphics/Color.hpp>

enum class EquipmentSlot {
    WEAPON_MAIN,
    WEAPON_OFF,
    HELMET,
    ARMOR,
    LEGS,
    BOOTS,
    ACCESSORY_1,
    ACCESSORY_2,
    SPECIAL,
    COUNT
};

enum class EquipmentQuality {
    COMMON = 0,     // White
    UNCOMMON = 1,   // Green
    RARE = 2,       // Blue
    EPIC = 3,       // Purple
    LEGENDARY = 4   // Orange
};

struct EquipmentStat {
    std::string name;
    float value;
    bool isPercentage;
};

struct Equipment {
    std::string id;
    std::string name;
    EquipmentSlot slot;
    EquipmentQuality quality;
    int level;
    int floorDropped;
    
    std::vector<EquipmentStat> stats;
    std::vector<std::string> specialEffects;
    
    // Quality drop rates
    static const std::map<EquipmentQuality, float> dropRates;
    
    // Generate random equipment
    static Equipment generate(int floor, EquipmentSlot slot, std::mt19937& rng);
    
    // Get quality color
    static sf::Color getQualityColor(EquipmentQuality quality);
    
    // Calculate number of affixes based on quality
    static int getAffixCount(EquipmentQuality quality);
};
