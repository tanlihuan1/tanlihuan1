#pragma once

#include <string>
#include <vector>
#include <random>

enum class SkillType {
    ACTIVE,      // Active skill that can be cast
    PASSIVE      // Passive buff
};

enum class TargetType {
    SELF,
    ENEMY,
    ALL_ENEMIES
};

struct SkillEffect {
    std::string name;
    float value;
    int duration;  // turns, 0 for permanent
    bool isBuff;
};

// Extended skill structure for skill system
struct ExtendedSkill {
    std::string id;
    std::string name;
    std::string description;
    SkillType type;
    TargetType targetType;
    
    // Combat effects
    float damageMultiplier;
    float cooldown;
    float currentCooldown;
    int manaCost;
    int energyCost;
    
    // Buff/Debuff effects
    std::vector<SkillEffect> effects;
    
    // Learning requirements
    int requiredLevel;
    int requiredFloor;
    
    bool isLearned;
    bool isEquipped;
    
    ExtendedSkill() : type(SkillType::ACTIVE), targetType(TargetType::ENEMY),
                      damageMultiplier(1.0f), cooldown(0.0f), currentCooldown(0.0f),
                      manaCost(0), energyCost(0), requiredLevel(1), requiredFloor(1),
                      isLearned(false), isEquipped(false) {}
    
    // Check if skill is ready to use
    bool isReady() const;
    
    // Reduce cooldown
    void reduceCooldown();
    
    // Use skill
    bool use();
};

// Skill database
class SkillDatabase {
public:
    static SkillDatabase& getInstance();
    
    // Get all skills
    const std::vector<ExtendedSkill>& getAllSkills() const;
    
    // Get skill by ID
    ExtendedSkill getSkill(const std::string& id) const;
    
    // Get skills by level requirement
    std::vector<ExtendedSkill> getSkillsByLevel(int level) const;
    
private:
    SkillDatabase();
    std::vector<ExtendedSkill> skills;
};

// Skill system manager
class SkillSystem {
public:
    static SkillSystem& getInstance();
    
    // Learn skill
    bool learnSkill(ExtendedSkill& skill, int playerLevel, int playerFloor);
    
    // Unlearn skill
    void unlearnSkill(std::vector<ExtendedSkill>& learnedSkills, const std::string& skillId);
    
    // Equip/unequip skill
    void equipSkill(std::vector<ExtendedSkill>& learnedSkills, const std::string& skillId, bool equip);
    
    // Get equipped skills
    std::vector<ExtendedSkill> getEquippedSkills(const std::vector<ExtendedSkill>& learnedSkills) const;
    
    // Reduce all cooldowns
    void reduceAllCooldowns(std::vector<ExtendedSkill>& learnedSkills);
    
private:
    SkillSystem() = default;
};
