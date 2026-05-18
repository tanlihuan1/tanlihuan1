#include <iostream>
#include <cmath>
#include "Equipment.hpp"
#include <SFML/Graphics/Color.hpp>

const std::map<EquipmentQuality, float> Equipment::dropRates = {
    {EquipmentQuality::COMMON, 0.50f},
    {EquipmentQuality::UNCOMMON, 0.30f},
    {EquipmentQuality::RARE, 0.15f},
    {EquipmentQuality::EPIC, 0.04f},
    {EquipmentQuality::LEGENDARY, 0.01f}
};

Equipment Equipment::generate(int floor, EquipmentSlot slot, std::mt19937& rng) {
    Equipment eq;
    
    // Generate quality based on rates
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    float roll = dist(rng);
    
    eq.quality = EquipmentQuality::COMMON;
    float cumulative = 0.0f;
    for (const auto& [quality, rate] : dropRates) {
        cumulative += rate;
        if (roll < cumulative) {
            eq.quality = quality;
            break;
        }
    }
    
    // Generate level based on quality and floor
    std::uniform_int_distribution<int> levelDist(1, std::max(1, floor / 5));
    eq.level = levelDist(rng);
    eq.floorDropped = floor;
    eq.slot = slot;
    
    // Generate name
    const char* qualityNames[] = {"普通", "优秀", "稀有", "史诗", "传说"};
    const char* slotNames[] = {"武器", "头盔", "护甲", "护腿", "鞋子", "饰品", "饰品", "特殊"};
    eq.name = std::string(qualityNames[(int)eq.quality]) + " " + slotNames[(int)slot];
    
    // Generate ID
    eq.id = "eq_" + std::to_string((int)slot) + "_" + std::to_string(floor) + "_" + std::to_string((int)eq.quality);
    
    // Generate stats based on quality
    int affixCount = getAffixCount(eq.quality);
    std::uniform_int_distribution<int> statType(0, 6);
    std::uniform_real_distribution<float> statValue(5.0f, 20.0f);
    
    for (int i = 0; i < affixCount; i++) {
        EquipmentStat stat;
        int type = statType(rng);
        
        switch (type) {
            case 0:
                stat.name = "attack";
                stat.value = statValue(rng) * eq.level;
                stat.isPercentage = false;
                break;
            case 1:
                stat.name = "hp";
                stat.value = statValue(rng) * 10 * eq.level;
                stat.isPercentage = false;
                break;
            case 2:
                stat.name = "defense";
                stat.value = statValue(rng) * 0.5 * eq.level;
                stat.isPercentage = false;
                break;
            case 3:
                stat.name = "critRate";
                stat.value = statValue(rng) * 0.1 * eq.level;
                stat.isPercentage = true;
                break;
            case 4:
                stat.name = "critDamage";
                stat.value = statValue(rng) * 0.2 * eq.level;
                stat.isPercentage = true;
                break;
            case 5:
                stat.name = "attackSpeed";
                stat.value = statValue(rng) * 0.1 * eq.level;
                stat.isPercentage = true;
                break;
            case 6:
                stat.name = "dodge";
                stat.value = statValue(rng) * 0.05 * eq.level;
                stat.isPercentage = true;
                break;
        }
        
        eq.stats.push_back(stat);
    }
    
    // Generate special effects for rare+ quality
    if (eq.quality >= EquipmentQuality::RARE) {
        const char* effects[] = {"吸血", "穿透", "连击", "反击", "雷霆", "冰霜"};
        std::uniform_int_distribution<int> effectDist(0, 5);
        int numEffects = (eq.quality >= EquipmentQuality::EPIC) ? 2 : 1;
        
        for (int i = 0; i < numEffects; i++) {
            eq.specialEffects.push_back(effects[effectDist(rng)]);
        }
    }
    
    return eq;
}

sf::Color Equipment::getQualityColor(EquipmentQuality quality) {
    switch (quality) {
        case EquipmentQuality::COMMON:
            return sf::Color(255, 255, 255);
        case EquipmentQuality::UNCOMMON:
            return sf::Color(0, 255, 0);
        case EquipmentQuality::RARE:
            return sf::Color(0, 150, 255);
        case EquipmentQuality::EPIC:
            return sf::Color(180, 0, 255);
        case EquipmentQuality::LEGENDARY:
            return sf::Color(255, 165, 0);
        default:
            return sf::Color(255, 255, 255);
    }
}

int Equipment::getAffixCount(EquipmentQuality quality) {
    switch (quality) {
        case EquipmentQuality::COMMON:
            return 1;
        case EquipmentQuality::UNCOMMON:
            return 2;
        case EquipmentQuality::RARE:
            return 3;
        case EquipmentQuality::EPIC:
            return 4;
        case EquipmentQuality::LEGENDARY:
            return 5;
        default:
            return 1;
    }
}
