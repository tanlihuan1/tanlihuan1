#include <iostream>
#include <cmath>
#include "Player.hpp"

Player::Player() : expToNextLevel(100), effectiveHp(100), effectiveAttack(10),
                   effectiveDefense(0), effectiveCritRate(0.05f), effectiveCritDamage(1.5f),
                   effectiveAttackSpeed(1.0f), effectiveDodge(0.0f),
                   characterClass(CharacterClass::WARRIOR), classSelected(false) {
    recalculateStats();
}

int Player::getEffectiveHp() const {
    return effectiveHp;
}

int Player::getEffectiveAttack() const {
    return effectiveAttack;
}

int Player::getEffectiveDefense() const {
    return effectiveDefense;
}

float Player::getEffectiveCritRate() const {
    return effectiveCritRate;
}

float Player::getEffectiveCritDamage() const {
    return effectiveCritDamage;
}

float Player::getEffectiveAttackSpeed() const {
    return effectiveAttackSpeed;
}

float Player::getEffectiveDodge() const {
    return effectiveDodge;
}

void Player::recalculateStats() {
    // Start with base attributes
    effectiveHp = attributes.maxHp;
    effectiveAttack = attributes.attack;
    effectiveDefense = attributes.defense;
    effectiveCritRate = attributes.critRate;
    effectiveCritDamage = attributes.critDamage;
    effectiveAttackSpeed = attributes.attackSpeed;
    effectiveDodge = attributes.dodge;
    
    // Apply class bonuses
    ClassSystem::getInstance().applyClassBonus(
        characterClass, level,
        effectiveHp, effectiveAttack, effectiveDefense,
        effectiveCritRate, effectiveCritDamage,
        effectiveDodge, effectiveAttackSpeed
    );
    
    // Add equipment bonuses
    for (const auto& [slot, eq] : equipment) {
        for (const auto& stat : eq.stats) {
            if (stat.name == "hp") {
                effectiveHp += stat.isPercentage ? effectiveHp * stat.value / 100.0f : stat.value;
            } else if (stat.name == "attack") {
                effectiveAttack += stat.isPercentage ? effectiveAttack * stat.value / 100.0f : stat.value;
            } else if (stat.name == "defense") {
                effectiveDefense += stat.isPercentage ? effectiveDefense * stat.value / 100.0f : stat.value;
            } else if (stat.name == "critRate") {
                effectiveCritRate += stat.value / 100.0f;
            } else if (stat.name == "critDamage") {
                effectiveCritDamage += stat.value / 100.0f;
            } else if (stat.name == "attackSpeed") {
                effectiveAttackSpeed += stat.value / 100.0f;
            } else if (stat.name == "dodge") {
                effectiveDodge += stat.value / 100.0f;
            }
        }
    }
    
    // Apply talent bonuses
    if (classSelected) {
        float hpF = effectiveHp;
        float attackF = effectiveAttack;
        float defenseF = effectiveDefense;
        float expF = static_cast<float>(exp);
        float goldF = static_cast<float>(gold);
        TalentSystem::getInstance().applyTalentBonuses(
            TalentSystem::getInstance().getTalentTree(characterClass),
            hpF, attackF, defenseF,
            effectiveCritRate, effectiveCritDamage,
            effectiveDodge, effectiveAttackSpeed,
            expF, goldF
        );
        effectiveHp = static_cast<int>(hpF);
        effectiveAttack = static_cast<int>(attackF);
        effectiveDefense = static_cast<int>(defenseF);
        exp = static_cast<int>(expF);
        gold = static_cast<int>(goldF);
    }
    
    // Cap crit rate at 100%
    if (effectiveCritRate > 1.0f) effectiveCritRate = 1.0f;
}

void Player::gainExp(int expAmount) {
    exp += expAmount;
    
    while (canLevelUp()) {
        levelUp();
    }
}

bool Player::canLevelUp() const {
    return exp >= expToNextLevel;
}

void Player::levelUp() {
    exp -= expToNextLevel;
    level++;
    expToNextLevel = calculateExpForLevel(level);
    
    // Increase base attributes
    attributes.maxHp += attributes.hpGrowth;
    attributes.attack += attributes.attackGrowth;
    attributes.hp = attributes.maxHp; // Full heal on level up
    
    std::cout << "升级了！当前等级：" << level << std::endl;
    
    recalculateStats();
}

int Player::calculateExpForLevel(int level) const {
    if (level <= 2) return 100;
    if (level <= 3) return 200;
    if (level <= 5) return 300;
    if (level <= 10) return 400;
    if (level <= 20) return 500;
    if (level <= 30) return 600;
    return (int)(600 * pow(1.2, level - 30));
}

void Player::equip(const Equipment& eq) {
    equipment[eq.slot] = eq;
    recalculateStats();
}

Equipment Player::getEquipment(EquipmentSlot slot) const {
    auto it = equipment.find(slot);
    if (it != equipment.end()) {
        return it->second;
    }
    return Equipment{};
}

float Player::getAverageEquipmentLevel() const {
    if (equipment.empty()) return 0.0f;
    
    float totalLevel = 0.0f;
    for (const auto& [slot, eq] : equipment) {
        totalLevel += eq.level;
    }
    return totalLevel / equipment.size();
}

void Player::takeDamage(int damage) {
    attributes.hp -= damage;
    if (attributes.hp < 0) attributes.hp = 0;
}

void Player::heal(int amount) {
    attributes.hp += amount;
    if (attributes.hp > attributes.maxHp) {
        attributes.hp = attributes.maxHp;
    }
}

bool Player::isAlive() const {
    return attributes.hp > 0;
}

void Player::reset() {
    level = 1;
    exp = 0;
    expToNextLevel = 100;
    floor = 1;
    gold = 0;
    gems = 0;
    souls = 0;
    
    attributes = Attributes{};
    equipment.clear();
    skills.clear();
    
    recalculateStats();
}
