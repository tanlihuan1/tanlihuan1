#pragma once

#include <string>
#include <vector>
#include <map>
#include "ClassSystem.hpp"

enum class TalentTier {
    TIER_1 = 1,
    TIER_2 = 2,
    TIER_3 = 3,
    TIER_4 = 4,
    TIER_5 = 5
};

enum class TalentType {
    PASSIVE,    // Passive stat boost
    ACTIVE,     // Active ability
    TRAIT       // Special trait
};

struct Talent {
    std::string id;
    std::string name;
    std::string description;
    TalentType type;
    TalentTier tier;
    
    // Requirements
    int requiredLevel;
    std::vector<std::string> prerequisites;
    
    // Effects
    float hpBonus;          // Percentage
    float attackBonus;      // Percentage
    float defenseBonus;     // Percentage
    float critRateBonus;    // Additive
    float critDamageBonus;  // Additive
    float dodgeBonus;       // Additive
    float attackSpeedBonus; // Percentage
    float expBonus;         // Percentage
    float goldBonus;        // Percentage
    
    // Active ability
    std::string abilityId;
    int maxPoints;
    int currentPoints;
    
    bool isUnlocked;
    
    Talent() : type(TalentType::PASSIVE), tier(TalentTier::TIER_1),
               requiredLevel(1), hpBonus(0), attackBonus(0), defenseBonus(0),
               critRateBonus(0), critDamageBonus(0), dodgeBonus(0),
               attackSpeedBonus(0), expBonus(0), goldBonus(0),
               maxPoints(1), currentPoints(0), isUnlocked(false) {}
};

struct TalentTree {
    CharacterClass classId;
    std::string name;
    std::vector<Talent> talents;
    int totalPoints;
    int earnedPoints;
    int spentPoints;
};

class TalentSystem {
public:
    static TalentSystem& getInstance();
    
    // Initialize talent tree for class
    void initializeTree(CharacterClass classId, int playerLevel);
    
    // Get talent tree for class
    TalentTree& getTalentTree(CharacterClass classId);
    
    // Can learn talent
    bool canLearnTalent(CharacterClass classId, const std::string& talentId) const;
    
    // Learn talent
    bool learnTalent(CharacterClass classId, const std::string& talentId);
    
    // Apply all talent bonuses
    void applyTalentBonuses(const TalentTree& tree,
                           float& hp, float& attack, float& defense,
                           float& critRate, float& critDamage,
                           float& dodge, float& attackSpeed,
                           float& exp, float& gold) const;
    
    // Get points available to spend
    int getAvailablePoints(CharacterClass classId) const;
    
    // Reset talent tree
    void resetTree(CharacterClass classId);
    
private:
    TalentSystem();
    TalentTree createWarriorTree();
    TalentTree createMageTree();
    TalentTree createRogueTree();
    TalentTree createPaladinTree();
    TalentTree createRangerTree();
    TalentTree createDemonHunterTree();
    
    std::map<CharacterClass, TalentTree> talentTrees;
};
