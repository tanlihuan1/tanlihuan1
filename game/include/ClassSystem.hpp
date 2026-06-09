#pragma once

#include <string>
#include <vector>
#include <map>

enum class CharacterClass {
    WARRIOR,    // 战士 - 高血量，高攻击
    MAGE,       // 法师 - 高暴击，高技能伤害
    ROGUE,      // 盗贼 - 高闪避，高暴击率
    PALADIN,    // 圣骑士 - 平衡，有治疗加成
    RANGER,     // 游侠 - 平衡，有装备加成
    DEMONHUNTER // 恶魔猎手 - 高风险高回报
};

struct ClassBonus {
    float hpMultiplier;
    float attackMultiplier;
    float defenseMultiplier;
    float critRateBonus;
    float critDamageBonus;
    float dodgeBonus;
    float attackSpeedBonus;
    float expBonus;
    float goldBonus;
};

struct ClassInfo {
    CharacterClass id;
    std::string name;
    std::string description;
    ClassBonus bonus;
    std::vector<std::string> startingSkills;
    std::string icon;
};

class ClassSystem {
public:
    static ClassSystem& getInstance();
    
    // Get class info
    ClassInfo getClassInfo(CharacterClass classId) const;
    
    // Get all classes
    const std::vector<ClassInfo>& getAllClasses() const;
    
    // Get class by name
    CharacterClass getClassByName(const std::string& name) const;
    
    // Apply class bonuses to attributes
    void applyClassBonus(CharacterClass classId, int level, 
                         int& hp, int& attack, int& defense,
                         float& critRate, float& critDamage, 
                         float& dodge, float& attackSpeed) const;
    
private:
    ClassSystem();
    std::vector<ClassInfo> classes;
    std::map<std::string, CharacterClass> nameToClass;
};
