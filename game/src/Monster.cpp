#include <iostream>
#include <cmath>
#include "Monster.hpp"

Monster::Monster() : currentHp(0), expReward(0), goldReward(0) {}

void Monster::scaleToPlayer(int playerLevel, float avgEquipLevel, int currentFloor) {
    level = playerLevel;
    floor = currentFloor;
    
    calculateStats(playerLevel, avgEquipLevel, currentFloor);
}

void Monster::calculateStats(int playerLevel, float avgEquipLevel, int currentFloor) {
    // Base scaling formula from design doc
    float baseMultiplier = (1.0f + avgEquipLevel * 0.1f) * (1.0f + playerLevel * 0.05f);
    float floorMultiplier = 1.0f + (currentFloor - 1) * 0.03f;
    float totalMultiplier = baseMultiplier * floorMultiplier;
    
    // Apply type multipliers
    float hpMult = getHpMultiplier(type);
    float atkMult = getAttackMultiplier(type);
    
    stats.hp = (int)(BASE_HP * totalMultiplier * hpMult);
    stats.attack = (int)(BASE_ATTACK * totalMultiplier * atkMult);
    stats.defense = (int)(BASE_DEFENSE * totalMultiplier);
    stats.critRate = 0.05f;
    stats.critDamage = 1.5f;
    stats.attackSpeed = 1.0f;
    
    currentHp = stats.hp;
    
    // Calculate rewards
    expReward = (int)(100 * totalMultiplier);
    goldReward = (int)(50 * totalMultiplier);
}

float Monster::getHpMultiplier(MonsterType type) {
    switch (type) {
        case MonsterType::NORMAL: return 1.0f;
        case MonsterType::ELITE: return 3.0f;
        case MonsterType::BOSS: return 10.0f;
        default: return 1.0f;
    }
}

float Monster::getAttackMultiplier(MonsterType type) {
    switch (type) {
        case MonsterType::NORMAL: return 1.0f;
        case MonsterType::ELITE: return 1.5f;
        case MonsterType::BOSS: return 2.0f;
        default: return 1.0f;
    }
}

void Monster::generateLoot(std::mt19937& rng) {
    // Drop chance based on monster type
    std::uniform_real_distribution<float> dropChance(0.0f, 1.0f);
    float chance = (type == MonsterType::BOSS) ? 1.0f : (type == MonsterType::ELITE ? 0.5f : 0.3f);
    
    if (dropChance(rng) < chance) {
        // Generate 1-3 items
        std::uniform_int_distribution<int> numItems(1, type == MonsterType::BOSS ? 3 : 1);
        int count = numItems(rng);
        
        for (int i = 0; i < count; i++) {
            std::uniform_int_distribution<int> slotDist(0, (int)EquipmentSlot::COUNT - 1);
            EquipmentSlot slot = (EquipmentSlot)slotDist(rng);
            
            loot.push_back(Equipment::generate(floor, slot, rng));
        }
    }
}

void Monster::takeDamage(int damage) {
    currentHp -= damage;
    if (currentHp < 0) currentHp = 0;
}

bool Monster::isAlive() const {
    return currentHp > 0;
}
