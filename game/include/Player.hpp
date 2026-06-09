#pragma once

#include <string>
#include <vector>
#include <map>
#include "Equipment.hpp"
#include "ClassSystem.hpp"
#include "TalentSystem.hpp"

struct Attributes {
    int hp = 100;
    int maxHp = 100;
    int attack = 10;
    int defense = 0;
    float critRate = 0.05f;
    float critDamage = 1.5f;
    float attackSpeed = 1.0f;
    float dodge = 0.0f;
    
    // Growth per level
    int hpGrowth = 30;
    int attackGrowth = 8;
};

struct Skill {
    std::string id;
    std::string name;
    std::string description;
    float cooldown;
    float damageMultiplier;
    bool isPassive;
};

class Player {
public:
    Player();
    
    // Core stats
    int level = 1;
    int exp = 0;
    int expToNextLevel;
    int floor = 1;
    int gold = 0;
    int gems = 0;
    int souls = 0;
    
    // Character class
    CharacterClass characterClass;
    bool classSelected;
    
    Attributes attributes;
    std::map<EquipmentSlot, Equipment> equipment;
    std::vector<Skill> skills;
    
    // Combat stats (calculated from base + equipment)
    int getEffectiveHp() const;
    int getEffectiveAttack() const;
    int getEffectiveDefense() const;
    float getEffectiveCritRate() const;
    float getEffectiveCritDamage() const;
    float getEffectiveAttackSpeed() const;
    float getEffectiveDodge() const;
    
    // Level system
    void gainExp(int expAmount);
    bool canLevelUp() const;
    void levelUp();
    
    // Equipment
    void equip(const Equipment& eq);
    Equipment getEquipment(EquipmentSlot slot) const;
    float getAverageEquipmentLevel() const;
    
    // Combat
    void takeDamage(int damage);
    void heal(int amount);
    bool isAlive() const;
    
    // Reset for new run
    void reset();
    
    // Recalculate stats (public for save system)
    void recalculateStats();
    
private:
    int calculateExpForLevel(int level) const;
    
    // Cached effective stats
    int effectiveHp;
    int effectiveAttack;
    int effectiveDefense;
    float effectiveCritRate;
    float effectiveCritDamage;
    float effectiveAttackSpeed;
    float effectiveDodge;
};
