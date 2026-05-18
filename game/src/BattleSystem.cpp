#include <iostream>
#include "BattleSystem.hpp"

BattleSystem::BattleSystem() {}

BattleResult BattleSystem::startBattle(Player& player, Monster& monster, std::mt19937& rng) {
    combatLog.clear();
    
    BattleResult result;
    result.playerWon = false;
    result.expGained = 0;
    result.goldGained = 0;
    result.damageDealt = 0;
    result.damageTaken = 0;
    
    log("战斗开始！玩家 vs " + monster.name);
    
    // Simple turn-based simulation
    float playerAttackSpeed = player.getEffectiveAttackSpeed();
    float monsterAttackSpeed = monster.stats.attackSpeed;
    
    float playerTimer = 0.0f;
    float monsterTimer = 0.0f;
    
    int turns = 0;
    const int maxTurns = 1000; // Prevent infinite loops
    
    while (player.isAlive() && monster.isAlive() && turns < maxTurns) {
        turns++;
        
        // Player turn
        playerTimer += 1.0f / playerAttackSpeed;
        if (playerTimer >= 1.0f) {
            playerTimer = 0.0f;
            
            int damage = calculateDamage(
                player.getEffectiveAttack(),
                monster.stats.defense,
                player.getEffectiveCritRate(),
                player.getEffectiveCritDamage(),
                rng
            );
            
            monster.takeDamage(damage);
            result.damageDealt += damage;
            log("玩家造成 " + std::to_string(damage) + " 点伤害");
        }
        
        // Monster turn
        monsterTimer += 1.0f / monsterAttackSpeed;
        if (monsterTimer >= 1.0f && monster.isAlive()) {
            monsterTimer = 0.0f;
            
            int damage = calculateDamage(
                monster.stats.attack,
                player.getEffectiveDefense(),
                monster.stats.critRate,
                monster.stats.critDamage,
                rng
            );
            
            player.takeDamage(damage);
            result.damageTaken += damage;
            log("怪物造成 " + std::to_string(damage) + " 点伤害");
        }
    }
    
    // Determine winner
    if (monster.isAlive()) {
        log("战斗失败！");
        result.playerWon = false;
    } else {
        log("战斗胜利！");
        result.playerWon = true;
        result.expGained = monster.expReward;
        result.goldGained = monster.goldReward;
        
        // Generate loot
        monster.generateLoot(rng);
        result.lootDropped = monster.loot;
    }
    
    return result;
}

int BattleSystem::calculateDamage(int attack, int defense, float critRate, float critDamage, std::mt19937& rng) {
    // Base damage
    int baseDamage = std::max(1, attack - defense / 2);
    
    // Crit check
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    float critMultiplier = (dist(rng) < critRate) ? critDamage : 1.0f;
    
    // Random variance (90% - 110%)
    std::uniform_real_distribution<float> variance(0.9f, 1.1f);
    float varianceMult = variance(rng);
    
    return (int)(baseDamage * critMultiplier * varianceMult);
}

BattleResult BattleSystem::simulate(Player& player, Monster& monster, std::mt19937& rng) {
    return startBattle(player, monster, rng);
}

const std::vector<std::string>& BattleSystem::getCombatLog() const {
    return combatLog;
}

void BattleSystem::log(const std::string& message) {
    combatLog.push_back(message);
    std::cout << "[战斗] " << message << std::endl;
}
