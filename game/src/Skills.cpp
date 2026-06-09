#include <iostream>
#include <algorithm>
#include "Skills.hpp"

// ExtendedSkill methods
bool ExtendedSkill::isReady() const {
    return currentCooldown <= 0;
}

void ExtendedSkill::reduceCooldown() {
    if (currentCooldown > 0) {
        currentCooldown--;
    }
}

bool ExtendedSkill::use() {
    if (!isReady()) {
        return false;
    }
    currentCooldown = cooldown;
    return true;
}

// ExtendedSkill Database
SkillDatabase& SkillDatabase::getInstance() {
    static SkillDatabase instance;
    return instance;
}

SkillDatabase::SkillDatabase() {
    // Define all skills
    
    // Warrior skills
    ExtendedSkill smash;
    smash.id = "smash";
    smash.name = "重击";
    smash.description = "对敌人造成 150% 的伤害";
    smash.type = SkillType::ACTIVE;
    smash.targetType = TargetType::ENEMY;
    smash.damageMultiplier = 1.5f;
    smash.cooldown = 3.0f;
    smash.requiredLevel = 1;
    skills.push_back(smash);
    
    ExtendedSkill cleave;
    cleave.id = "cleave";
    cleave.name = "顺劈斩";
    cleave.description = "对所有敌人造成 80% 伤害";
    cleave.type = SkillType::ACTIVE;
    cleave.targetType = TargetType::ALL_ENEMIES;
    cleave.damageMultiplier = 0.8f;
    cleave.cooldown = 4.0f;
    cleave.requiredLevel = 5;
    skills.push_back(cleave);
    
    ExtendedSkill whirlwind;
    whirlwind.id = "whirlwind";
    whirlwind.name = "旋风斩";
    whirlwind.description = "对所有敌人造成 120% 伤害，但降低自身防御 3 回合";
    whirlwind.type = SkillType::ACTIVE;
    whirlwind.targetType = TargetType::ALL_ENEMIES;
    whirlwind.damageMultiplier = 1.2f;
    whirlwind.cooldown = 6.0f;
    whirlwind.requiredLevel = 10;
    whirlwind.effects.push_back({"defense_down", -0.3f, 3, false});
    skills.push_back(whirlwind);
    
    // Mage skills
    ExtendedSkill fireball;
    fireball.id = "fireball";
    fireball.name = "火球术";
    fireball.description = "对敌人造成 200% 伤害";
    fireball.type = SkillType::ACTIVE;
    fireball.targetType = TargetType::ENEMY;
    fireball.damageMultiplier = 2.0f;
    fireball.cooldown = 4.0f;
    fireball.requiredLevel = 3;
    skills.push_back(fireball);
    
    ExtendedSkill iceNova;
    iceNova.id = "iceNova";
    iceNova.name = "冰霜新星";
    iceNova.description = "对所有敌人造成 100% 伤害并降低攻速";
    iceNova.type = SkillType::ACTIVE;
    iceNova.targetType = TargetType::ALL_ENEMIES;
    iceNova.damageMultiplier = 1.0f;
    iceNova.cooldown = 5.0f;
    iceNova.requiredLevel = 8;
    iceNova.effects.push_back({"attack_speed_down", -0.3f, 2, false});
    skills.push_back(iceNova);
    
    ExtendedSkill lightningBolt;
    lightningBolt.id = "lightningBolt";
    lightningBolt.name = "闪电链";
    lightningBolt.description = "对敌人造成 180% 伤害，并弹射 2 次";
    lightningBolt.type = SkillType::ACTIVE;
    lightningBolt.targetType = TargetType::ENEMY;
    lightningBolt.damageMultiplier = 1.8f;
    lightningBolt.cooldown = 4.0f;
    lightningBolt.requiredLevel = 12;
    skills.push_back(lightningBolt);
    
    // Rogue skills
    ExtendedSkill backstab;
    backstab.id = "backstab";
    backstab.name = "背刺";
    backstab.description = "对敌人造成 250% 伤害，需要暴击后使用";
    backstab.type = SkillType::ACTIVE;
    backstab.targetType = TargetType::ENEMY;
    backstab.damageMultiplier = 2.5f;
    backstab.cooldown = 4.0f;
    backstab.requiredLevel = 4;
    skills.push_back(backstab);
    
    ExtendedSkill poison;
    poison.id = "poison";
    poison.name = "淬毒";
    poison.description = "使武器附带毒素，3 回合内每回合造成 30% 伤害";
    poison.type = SkillType::ACTIVE;
    poison.targetType = TargetType::SELF;
    poison.damageMultiplier = 0.0f;
    poison.cooldown = 5.0f;
    poison.effects.push_back({"poison", 0.3f, 3, true});
    poison.requiredLevel = 7;
    skills.push_back(poison);
    
    ExtendedSkill shadowstep;
    shadowstep.id = "shadowstep";
    shadowstep.name = "暗影步";
    shadowstep.description = "闪避下一次攻击，并造成 150% 伤害";
    shadowstep.type = SkillType::ACTIVE;
    shadowstep.targetType = TargetType::SELF;
    shadowstep.damageMultiplier = 1.5f;
    shadowstep.cooldown = 5.0f;
    shadowstep.effects.push_back({"dodge_up", 1.0f, 1, true});
    shadowstep.requiredLevel = 15;
    skills.push_back(shadowstep);
    
    // Passive skills
    ExtendedSkill strength;
    strength.id = "strength";
    strength.name = "力量精通";
    strength.description = "永久增加 10% 攻击力";
    strength.type = SkillType::PASSIVE;
    strength.targetType = TargetType::SELF;
    strength.damageMultiplier = 0.0f;
    strength.cooldown = 0.0f;
    strength.requiredLevel = 6;
    strength.effects.push_back({"attack_up", 0.1f, 0, true});
    skills.push_back(strength);
    
    ExtendedSkill vitality;
    vitality.id = "vitality";
    vitality.name = "生命力";
    vitality.description = "永久增加 15% 最大生命值";
    vitality.type = SkillType::PASSIVE;
    vitality.targetType = TargetType::SELF;
    vitality.damageMultiplier = 0.0f;
    vitality.cooldown = 0.0f;
    vitality.requiredLevel = 9;
    vitality.effects.push_back({"hp_up", 0.15f, 0, true});
    skills.push_back(vitality);
    
    ExtendedSkill precision;
    precision.id = "precision";
    precision.name = "精准";
    precision.description = "永久增加 5% 暴击率";
    precision.type = SkillType::PASSIVE;
    precision.targetType = TargetType::SELF;
    precision.damageMultiplier = 0.0f;
    precision.cooldown = 0.0f;
    precision.requiredLevel = 11;
    precision.effects.push_back({"crit_rate_up", 0.05f, 0, true});
    skills.push_back(precision);
}

const std::vector<ExtendedSkill>& SkillDatabase::getAllSkills() const {
    return skills;
}

ExtendedSkill SkillDatabase::getSkill(const std::string& id) const {
    for (const auto& skill : skills) {
        if (skill.id == id) {
            return skill;
        }
    }
    return ExtendedSkill();
}

std::vector<ExtendedSkill> SkillDatabase::getSkillsByLevel(int level) const {
    std::vector<ExtendedSkill> result;
    for (const auto& skill : skills) {
        if (skill.requiredLevel <= level) {
            result.push_back(skill);
        }
    }
    return result;
}

// ExtendedSkill System
SkillSystem& SkillSystem::getInstance() {
    static SkillSystem instance;
    return instance;
}

bool SkillSystem::learnSkill(ExtendedSkill& skill, int playerLevel, int playerFloor) {
    if (skill.isLearned) {
        std::cout << "技能已学会！" << std::endl;
        return false;
    }
    
    if (playerLevel < skill.requiredLevel) {
        std::cout << "等级不足！需要等级：" << skill.requiredLevel << std::endl;
        return false;
    }
    
    if (playerFloor < skill.requiredFloor) {
        std::cout << "进度不足！需要到达第" << skill.requiredFloor << "层" << std::endl;
        return false;
    }
    
    skill.isLearned = true;
    std::cout << "学会技能：" << skill.name << std::endl;
    return true;
}

void SkillSystem::unlearnSkill(std::vector<ExtendedSkill>& learnedSkills, const std::string& skillId) {
    for (auto& skill : learnedSkills) {
        if (skill.id == skillId) {
            skill.isLearned = false;
            skill.isEquipped = false;
            std::cout << "已遗忘技能：" << skill.name << std::endl;
            break;
        }
    }
}

void SkillSystem::equipSkill(std::vector<ExtendedSkill>& learnedSkills, const std::string& skillId, bool equip) {
    for (auto& skill : learnedSkills) {
        if (skill.id == skillId) {
            skill.isEquipped = equip;
            std::cout << (equip ? "装备" : "卸下") << "技能：" << skill.name << std::endl;
            break;
        }
    }
}

std::vector<ExtendedSkill> SkillSystem::getEquippedSkills(const std::vector<ExtendedSkill>& learnedSkills) const {
    std::vector<ExtendedSkill> equipped;
    for (const auto& skill : learnedSkills) {
        if (skill.isEquipped && skill.isLearned) {
            equipped.push_back(skill);
        }
    }
    return equipped;
}

void SkillSystem::reduceAllCooldowns(std::vector<ExtendedSkill>& learnedSkills) {
    for (auto& skill : learnedSkills) {
        if (skill.isLearned) {
            skill.reduceCooldown();
        }
    }
}
