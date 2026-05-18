#pragma once

#include "Player.hpp"
#include "Monster.hpp"

struct BattleResult {
    bool playerWon;
    int expGained;
    int goldGained;
    std::vector<Equipment> lootDropped;
    int damageDealt;
    int damageTaken;
};

class BattleSystem {
public:
    BattleSystem();
    
    // Start a battle
    BattleResult startBattle(Player& player, Monster& monster, std::mt19937& rng);
    
    // Damage calculation
    int calculateDamage(int attack, int defense, float critRate, float critDamage, std::mt19937& rng);
    
    // Combat simulation (auto-battle for quick mode)
    BattleResult simulate(Player& player, Monster& monster, std::mt19937& rng);
    
    // Get combat log
    const std::vector<std::string>& getCombatLog() const;
    
private:
    std::vector<std::string> combatLog;
    
    void log(const std::string& message);
};
