#include <iostream>
#include "TalentSystem.hpp"
#include "ClassSystem.hpp"

TalentSystem& TalentSystem::getInstance() {
    static TalentSystem instance;
    return instance;
}

TalentSystem::TalentSystem() {
    // Talent trees are created on-demand
}

void TalentSystem::initializeTree(CharacterClass classId, int playerLevel) {
    TalentTree tree;
    tree.classId = classId;
    tree.totalPoints = 0;
    tree.earnedPoints = (playerLevel / 5);  // 1 point per 5 levels
    tree.spentPoints = 0;
    
    switch (classId) {
        case CharacterClass::WARRIOR:
            tree = createWarriorTree();
            break;
        case CharacterClass::MAGE:
            tree = createMageTree();
            break;
        case CharacterClass::ROGUE:
            tree = createRogueTree();
            break;
        case CharacterClass::PALADIN:
            tree = createPaladinTree();
            break;
        case CharacterClass::RANGER:
            tree = createRangerTree();
            break;
        case CharacterClass::DEMONHUNTER:
            tree = createDemonHunterTree();
            break;
    }
    
    tree.earnedPoints = (playerLevel / 5);
    talentTrees[classId] = tree;
}

TalentTree& TalentSystem::getTalentTree(CharacterClass classId) {
    return talentTrees[classId];
}

bool TalentSystem::canLearnTalent(CharacterClass classId, const std::string& talentId) const {
    auto it = talentTrees.find(classId);
    if (it == talentTrees.end()) {
        return false;
    }
    
    const TalentTree& tree = it->second;
    for (const auto& talent : tree.talents) {
        if (talent.id == talentId) {
            if (talent.currentPoints >= talent.maxPoints) {
                return false;
            }
            
            // Check prerequisites
            for (const auto& prereq : talent.prerequisites) {
                bool found = false;
                for (const auto& t : tree.talents) {
                    if (t.id == prereq && t.currentPoints >= t.maxPoints) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    return false;
                }
            }
            
            return true;
        }
    }
    return false;
}

bool TalentSystem::learnTalent(CharacterClass classId, const std::string& talentId) {
    auto it = talentTrees.find(classId);
    if (it == talentTrees.end()) {
        return false;
    }
    
    TalentTree& tree = it->second;
    if (getAvailablePoints(classId) <= 0) {
        std::cout << "天赋点不足！" << std::endl;
        return false;
    }
    
    for (auto& talent : tree.talents) {
        if (talent.id == talentId) {
            if (canLearnTalent(classId, talentId)) {
                talent.currentPoints++;
                tree.spentPoints++;
                std::cout << "习得天赋：" << talent.name << std::endl;
                return true;
            } else {
                std::cout << "无法满足天赋前置条件！" << std::endl;
                return false;
            }
        }
    }
    return false;
}

void TalentSystem::applyTalentBonuses(const TalentTree& tree,
                                       float& hp, float& attack, float& defense,
                                       float& critRate, float& critDamage,
                                       float& dodge, float& attackSpeed,
                                       float& exp, float& gold) const {
    for (const auto& talent : tree.talents) {
        if (talent.currentPoints > 0) {
            float points = static_cast<float>(talent.currentPoints);
            hp += (hp * talent.hpBonus * points);
            attack += (attack * talent.attackBonus * points);
            defense += (defense * talent.defenseBonus * points);
            critRate += talent.critRateBonus * points;
            critDamage += talent.critDamageBonus * points;
            dodge += talent.dodgeBonus * points;
            attackSpeed += (attackSpeed * talent.attackSpeedBonus * points);
            exp += (exp * talent.expBonus * points);
            gold += (gold * talent.goldBonus * points);
        }
    }
}

int TalentSystem::getAvailablePoints(CharacterClass classId) const {
    auto it = talentTrees.find(classId);
    if (it == talentTrees.end()) {
        return 0;
    }
    return it->second.earnedPoints - it->second.spentPoints;
}

void TalentSystem::resetTree(CharacterClass classId) {
    auto it = talentTrees.find(classId);
    if (it != talentTrees.end()) {
        for (auto& talent : it->second.talents) {
            talent.currentPoints = 0;
        }
        it->second.spentPoints = 0;
        std::cout << "天赋树已重置" << std::endl;
    }
}

// Warrior Talent Tree
TalentTree TalentSystem::createWarriorTree() {
    TalentTree tree;
    tree.classId = CharacterClass::WARRIOR;
    tree.name = "战士天赋树";
    
    // Tier 1
    Talent brutalBlows;
    brutalBlows.id = "warrior_brutal";
    brutalBlows.name = "残忍打击";
    brutalBlows.description = "普通攻击有 10% 几率造成 50% 额外伤害";
    brutalBlows.tier = TalentTier::TIER_1;
    brutalBlows.requiredLevel = 1;
    brutalBlows.critDamageBonus = 0.15f;
    brutalBlows.maxPoints = 3;
    tree.talents.push_back(brutalBlows);
    
    Talent toughness;
    toughness.id = "warrior_tough";
    toughness.name = "坚韧";
    toughness.description = "增加 5% 最大生命值";
    toughness.tier = TalentTier::TIER_1;
    toughness.requiredLevel = 1;
    toughness.hpBonus = 0.05f;
    toughness.maxPoints = 3;
    toughness.prerequisites = {};
    tree.talents.push_back(toughness);
    
    // Tier 2
    Talent cleaveMaster;
    cleaveMaster.id = "warrior_cleave";
    cleaveMaster.name = "顺劈大师";
    cleaveMaster.description = "顺劈斩额外攻击一个目标";
    cleaveMaster.tier = TalentTier::TIER_2;
    cleaveMaster.requiredLevel = 10;
    cleaveMaster.attackBonus = 0.03f;
    cleaveMaster.maxPoints = 1;
    cleaveMaster.prerequisites = {"warrior_brutal"};
    tree.talents.push_back(cleaveMaster);
    
    // Tier 3
    Talent rampage;
    rampage.id = "warrior_rampage";
    rampage.name = "狂暴";
    rampage.description = "击杀敌人后增加 20% 攻击速度，持续 5 秒";
    rampage.tier = TalentTier::TIER_3;
    rampage.requiredLevel = 20;
    rampage.attackSpeedBonus = 0.05f;
    rampage.maxPoints = 3;
    rampage.prerequisites = {"warrior_cleave"};
    tree.talents.push_back(rampage);
    
    // Tier 4
    Talent execute;
    execute.id = "warrior_execute";
    execute.name = "斩杀";
    execute.description = "对生命值低于 30% 的敌人造成 30% 额外伤害";
    execute.tier = TalentTier::TIER_4;
    execute.requiredLevel = 30;
    execute.attackBonus = 0.05f;
    execute.maxPoints = 1;
    execute.prerequisites = {"warrior_rampage"};
    tree.talents.push_back(execute);
    
    // Tier 5
    Talent avatar;
    avatar.id = "warrior_avatar";
    avatar.name = "天神下凡";
    avatar.description = "所有技能冷却减少 50%";
    avatar.tier = TalentTier::TIER_5;
    avatar.requiredLevel = 40;
    avatar.critRateBonus = 0.1f;
    avatar.maxPoints = 1;
    avatar.prerequisites = {"warrior_execute"};
    tree.talents.push_back(avatar);
    
    return tree;
}

// Mage Talent Tree
TalentTree TalentSystem::createMageTree() {
    TalentTree tree;
    tree.classId = CharacterClass::MAGE;
    tree.name = "法师天赋树";
    
    Talent arcaneFocus;
    arcaneFocus.id = "mage_focus";
    arcaneFocus.name = "奥术专注";
    arcaneFocus.description = "减少技能冷却 5%";
    arcaneFocus.tier = TalentTier::TIER_1;
    arcaneFocus.requiredLevel = 1;
    arcaneFocus.critRateBonus = 0.03f;
    arcaneFocus.maxPoints = 3;
    tree.talents.push_back(arcaneFocus);
    
    Talent elementalAffinity;
    elementalAffinity.id = "mage_elemental";
    elementalAffinity.name = "元素亲和";
    elementalAffinity.description = "所有元素伤害增加 8%";
    elementalAffinity.tier = TalentTier::TIER_2;
    elementalAffinity.requiredLevel = 10;
    elementalAffinity.critDamageBonus = 0.1f;
    elementalAffinity.maxPoints = 3;
    elementalAffinity.prerequisites = {"mage_focus"};
    tree.talents.push_back(elementalAffinity);
    
    Talent iceVeins;
    iceVeins.id = "mage_ice";
    iceVeins.name = "冰冷血脉";
    iceVeins.description = "攻击有 15% 几率冻结敌人";
    iceVeins.tier = TalentTier::TIER_3;
    iceVeins.requiredLevel = 20;
    iceVeins.dodgeBonus = 0.05f;
    iceVeins.maxPoints = 1;
    iceVeins.prerequisites = {"mage_elemental"};
    tree.talents.push_back(iceVeins);
    
    return tree;
}

// Rogue Talent Tree
TalentTree TalentSystem::createRogueTree() {
    TalentTree tree;
    tree.classId = CharacterClass::ROGUE;
    tree.name = "盗贼天赋树";
    
    Talent sneakAttack;
    sneakAttack.id = "rogue_sneak";
    sneakAttack.name = "偷袭";
    sneakAttack.description = "背刺技能有 20% 几率不触发冷却";
    sneakAttack.tier = TalentTier::TIER_1;
    sneakAttack.requiredLevel = 1;
    sneakAttack.critRateBonus = 0.05f;
    sneakAttack.maxPoints = 3;
    tree.talents.push_back(sneakAttack);
    
    return tree;
}

// Paladin Talent Tree
TalentTree TalentSystem::createPaladinTree() {
    TalentTree tree;
    tree.classId = CharacterClass::PALADIN;
    tree.name = "圣骑士天赋树";
    
    Talent blessing;
    blessing.id = "paladin_bless";
    blessing.name = "祝福";
    blessing.description = "治疗量增加 10%";
    blessing.tier = TalentTier::TIER_1;
    blessing.requiredLevel = 1;
    blessing.hpBonus = 0.03f;
    blessing.defenseBonus = 0.03f;
    blessing.maxPoints = 3;
    tree.talents.push_back(blessing);
    
    return tree;
}

// Ranger Talent Tree
TalentTree TalentSystem::createRangerTree() {
    TalentTree tree;
    tree.classId = CharacterClass::RANGER;
    tree.name = "游侠天赋树";
    tree.totalPoints = 0;
    tree.earnedPoints = 0;
    tree.spentPoints = 0;
    
    Talent marksmanship;
    marksmanship.id = "ranger_mark";
    marksmanship.name = "神射手";
    marksmanship.description = "攻击速度增加 5%";
    marksmanship.tier = TalentTier::TIER_1;
    marksmanship.requiredLevel = 1;
    marksmanship.attackSpeedBonus = 0.05f;
    marksmanship.maxPoints = 3;
    tree.talents.push_back(marksmanship);
    
    return tree;
}

// Demon Hunter Talent Tree
TalentTree TalentSystem::createDemonHunterTree() {
    TalentTree tree;
    tree.classId = CharacterClass::DEMONHUNTER;
    tree.name = "恶魔猎手天赋树";
    tree.totalPoints = 0;
    tree.earnedPoints = 0;
    tree.spentPoints = 0;
    
    Talent FelBarrage;
    FelBarrage.id = "dh_fel";
    FelBarrage.name = "邪能弹幕";
    FelBarrage.description = "所有攻击附带邪能伤害";
    FelBarrage.tier = TalentTier::TIER_1;
    FelBarrage.requiredLevel = 1;
    FelBarrage.critDamageBonus = 0.1f;
    FelBarrage.maxPoints = 3;
    tree.talents.push_back(FelBarrage);
    
    return tree;
}
