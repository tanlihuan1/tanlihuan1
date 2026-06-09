#pragma once

#include <string>
#include <vector>
#include <random>
#include "Equipment.hpp"
#include "Player.hpp"

enum class ShopItemType {
    EQUIPMENT,
    POTION,
    SKILL_BOOK
};

struct ShopItem {
    ShopItemType type;
    Equipment equipment;
    std::string name;
    int price;
    bool isOwned;
    
    // For potions
    int healAmount;
    int buffTurns;
    
    // For skill books
    Skill skill;
};

class Shop {
public:
    Shop();
    
    // Generate shop inventory
    void generateInventory(int floor, std::mt19937& rng);
    
    // Display shop UI
    void displayUI(Player& player);
    
    // Buy item
    bool buyItem(int index, Player& player);
    
    // Sell item
    bool sellItem(int equipmentIndex, Player& player);
    
    // Get shop items
    const std::vector<ShopItem>& getItems() const;
    
private:
    std::vector<ShopItem> items;
    int refreshCost;
    
    // Generate random item
    ShopItem generateRandomItem(int floor, std::mt19937& rng);
    
    // Calculate item price
    int calculatePrice(const ShopItem& item) const;
};
