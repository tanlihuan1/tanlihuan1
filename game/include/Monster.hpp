#pragma once

#include <string>
#include <vector>
#include "Equipment.hpp"

enum class MonsterType {
    NORMAL,
    ELITE,
    BOSS
};

struct MonsterStats {
    int hp;
    int attack;
    int defense;
    float critRate;
    float critDamage;
    float attackSpeed;
};

class Monster {
public:
    Monster();
    
    std::string id;
    std::string name;
    MonsterType type;
    int level;
    int floor;
    
    MonsterStats stats;
    int currentHp;
    std::vector<std::string> skills;
    std::vector<std::string> affixes;
    
    // Rewards
    int expReward;
    int goldReward;
    std::vector<Equipment> loot;
    
    // Scale monster based on player
    void scaleToPlayer(int playerLevel, float avgEquipLevel, int currentFloor);
    
    // Generate loot
    void generateLoot(std::mt19937& rng);
    
    // Combat
    void takeDamage(int damage);
    bool isAlive() const;
    
    // Get monster type multiplier
    static float getHpMultiplier(MonsterType type);
    static float getAttackMultiplier(MonsterType type);
    
private:
    // Base stats for scaling
    static const int BASE_HP = 50;
    static const int BASE_ATTACK = 8;
    static const int BASE_DEFENSE = 0;
    
    // Scaling formula
    void calculateStats(int playerLevel, float avgEquipLevel, int currentFloor);
};
