#include <algorithm>
#include "ClassSystem.hpp"

ClassSystem& ClassSystem::getInstance() {
    static ClassSystem instance;
    return instance;
}

ClassSystem::ClassSystem() {
    // Warrior
    ClassInfo warrior;
    warrior.id = CharacterClass::WARRIOR;
    warrior.name = "战士";
    warrior.description = "近战大师，拥有强大的生命值和攻击力";
    warrior.bonus = {1.2f, 1.15f, 1.1f, 0.0f, 0.1f, 0.0f, 0.0f, 0.0f, 0.0f};
    warrior.startingSkills = {"smash", "strength"};
    warrior.icon = "⚔️";
    classes.push_back(warrior);
    nameToClass["战士"] = CharacterClass::WARRIOR;
    
    // Mage
    ClassInfo mage;
    mage.id = CharacterClass::MAGE;
    mage.name = "法师";
    mage.description = "远程魔法大师，拥有高暴击和技能伤害";
    mage.bonus = {0.9f, 0.95f, 0.85f, 0.1f, 0.3f, 0.0f, 0.0f, 0.1f, 0.0f};
    mage.startingSkills = {"fireball", "precision"};
    mage.icon = "🔮";
    classes.push_back(mage);
    nameToClass["法师"] = CharacterClass::MAGE;
    
    // Rogue
    ClassInfo rogue;
    rogue.id = CharacterClass::ROGUE;
    rogue.name = "盗贼";
    rogue.description = "敏捷刺客，拥有高闪避和暴击率";
    rogue.bonus = {1.0f, 1.05f, 0.9f, 0.15f, 0.2f, 0.1f, 0.1f, 0.0f, 0.1f};
    rogue.startingSkills = {"backstab", "poison"};
    rogue.icon = "🗡️";
    classes.push_back(rogue);
    nameToClass["盗贼"] = CharacterClass::ROGUE;
    
    // Paladin
    ClassInfo paladin;
    paladin.id = CharacterClass::PALADIN;
    paladin.name = "圣骑士";
    paladin.description = "神圣守护者，平衡攻防，有治疗加成";
    paladin.bonus = {1.15f, 1.0f, 1.15f, 0.05f, 0.1f, 0.02f, 0.0f, 0.05f, 0.05f};
    paladin.startingSkills = {"smash", "vitality"};
    paladin.icon = "🛡️";
    classes.push_back(paladin);
    nameToClass["圣骑士"] = CharacterClass::PALADIN;
    
    // Ranger
    ClassInfo ranger;
    ranger.id = CharacterClass::RANGER;
    ranger.name = "游侠";
    ranger.description = "远程射手，装备效果更好";
    ranger.bonus = {1.05f, 1.05f, 1.0f, 0.08f, 0.15f, 0.05f, 0.05f, 0.0f, 0.05f};
    ranger.startingSkills = {"precision", "strength"};
    ranger.icon = "🏹";
    classes.push_back(ranger);
    nameToClass["游侠"] = CharacterClass::RANGER;
    
    // Demon Hunter
    ClassInfo demonhunter;
    demonhunter.id = CharacterClass::DEMONHUNTER;
    demonhunter.name = "恶魔猎手";
    demonhunter.description = "高风险高回报，低血量时伤害大幅提升";
    demonhunter.bonus = {0.85f, 1.1f, 0.95f, 0.2f, 0.4f, 0.08f, 0.05f, 0.0f, 0.0f};
    demonhunter.startingSkills = {"cleave", "precision"};
    demonhunter.icon = "👿";
    classes.push_back(demonhunter);
    nameToClass["恶魔猎手"] = CharacterClass::DEMONHUNTER;
}

ClassInfo ClassSystem::getClassInfo(CharacterClass classId) const {
    for (const auto& cls : classes) {
        if (cls.id == classId) {
            return cls;
        }
    }
    return classes[0]; // Default to warrior
}

const std::vector<ClassInfo>& ClassSystem::getAllClasses() const {
    return classes;
}

CharacterClass ClassSystem::getClassByName(const std::string& name) const {
    auto it = nameToClass.find(name);
    if (it != nameToClass.end()) {
        return it->second;
    }
    return CharacterClass::WARRIOR;
}

void ClassSystem::applyClassBonus(CharacterClass classId, int level,
                                   int& hp, int& attack, int& defense,
                                   float& critRate, float& critDamage,
                                   float& dodge, float& attackSpeed) const {
    ClassInfo info = getClassInfo(classId);
    const ClassBonus& bonus = info.bonus;
    
    hp = static_cast<int>(hp * bonus.hpMultiplier);
    attack = static_cast<int>(attack * bonus.attackMultiplier);
    defense = static_cast<int>(defense * bonus.defenseMultiplier);
    critRate += bonus.critRateBonus;
    critDamage += bonus.critDamageBonus;
    dodge += bonus.dodgeBonus;
    attackSpeed += bonus.attackSpeedBonus;
}
