#include <iostream>
#include <sstream>
#include <algorithm>
#include "Shop.hpp"
#include "Constants.hpp"

Shop::Shop() : refreshCost(50) {
}

void Shop::generateInventory(int floor, std::mt19937& rng) {
    items.clear();
    
    std::uniform_int_distribution<> itemCountDist(3, 5);
    int itemCount = itemCountDist(rng);
    
    for (int i = 0; i < itemCount; i++) {
        items.push_back(generateRandomItem(floor, rng));
    }
}

ShopItem Shop::generateRandomItem(int floor, std::mt19937& rng) {
    ShopItem item;
    item.isOwned = false;
    
    std::uniform_int_distribution<> typeDist(0, 2);
    int type = typeDist(rng);
    
    switch (type) {
        case 0: {  // Equipment
            item.type = ShopItemType::EQUIPMENT;
            std::uniform_int_distribution<> slotDist(0, static_cast<int>(EquipmentSlot::SPECIAL));
            EquipmentSlot slot = static_cast<EquipmentSlot>(slotDist(rng));
            item.equipment = Equipment::generate(floor, slot, rng);
            item.name = item.equipment.name;
            item.price = calculatePrice(item);
            break;
        }
        case 1: {  // Potion
            item.type = ShopItemType::POTION;
            std::uniform_int_distribution<> potionDist(0, 2);
            int potionType = potionDist(rng);
            
            if (potionType == 0) {
                item.name = "小型生命药水";
                item.healAmount = 50;
            } else if (potionType == 1) {
                item.name = "中型生命药水";
                item.healAmount = 100;
            } else {
                item.name = "大型生命药水";
                item.healAmount = 200;
            }
            
            item.price = item.healAmount / 2;
            item.buffTurns = 0;
            break;
        }
        case 2: {  // Skill book (placeholder)
            item.type = ShopItemType::SKILL_BOOK;
            item.name = "技能书：重击";
            item.skill.id = "smash";
            item.skill.name = "重击";
            item.skill.description = "造成 150% 伤害";
            item.skill.cooldown = 3.0f;
            item.skill.damageMultiplier = 1.5f;
            item.skill.isPassive = false;
            item.price = 100;
            item.buffTurns = 0;
            break;
        }
    }
    
    return item;
}

int Shop::calculatePrice(const ShopItem& item) const {
    if (item.type == ShopItemType::POTION || item.type == ShopItemType::SKILL_BOOK) {
        return item.price;
    }
    
    // Equipment price based on quality and level
    int basePrice = 50;
    float qualityMultiplier = 1.0f;
    
    switch (item.equipment.quality) {
        case EquipmentQuality::COMMON:
            qualityMultiplier = 1.0f;
            break;
        case EquipmentQuality::UNCOMMON:
            qualityMultiplier = 2.0f;
            break;
        case EquipmentQuality::RARE:
            qualityMultiplier = 4.0f;
            break;
        case EquipmentQuality::EPIC:
            qualityMultiplier = 8.0f;
            break;
        case EquipmentQuality::LEGENDARY:
            qualityMultiplier = 15.0f;
            break;
    }
    
    return static_cast<int>(basePrice * item.equipment.level * qualityMultiplier);
}

void Shop::displayUI(Player& player) {
    std::cout << "\n===== 商店 =====" << std::endl;
    std::cout << "金币：" << player.gold << std::endl;
    std::cout << "================" << std::endl;
    
    std::cout << "\n【可购买物品】" << std::endl;
    for (size_t i = 0; i < items.size(); i++) {
        const auto& item = items[i];
        std::cout << (i + 1) << ". " << item.name;
        
        if (item.type == ShopItemType::EQUIPMENT) {
            std::cout << " (装备)";
        } else if (item.type == ShopItemType::POTION) {
            std::cout << " (恢复 " << item.healAmount << " HP)";
        } else if (item.type == ShopItemType::SKILL_BOOK) {
            std::cout << " (技能)";
        }
        
        std::cout << " - " << item.price << " 金币" << std::endl;
    }
    
    std::cout << "\n【出售装备】" << std::endl;
    std::cout << "按装备槽位出售 (输入槽位编号):" << std::endl;
    for (int i = 0; i < static_cast<int>(EquipmentSlot::COUNT); i++) {
        EquipmentSlot slot = static_cast<EquipmentSlot>(i);
        Equipment eq = player.getEquipment(slot);
        if (!eq.id.empty()) {
            int sellPrice = static_cast<int>(calculatePrice(ShopItem{ShopItemType::EQUIPMENT, eq, "", 0, false, 0, 0, Skill{}}) * 0.5);
            std::cout << (i + 100) << ". " << eq.name << " - 出售得 " << sellPrice << " 金币" << std::endl;
        }
    }
    
    std::cout << "\n0. 离开商店" << std::endl;
    std::cout << "r. 刷新商店 (花费 " << refreshCost << " 金币)" << std::endl;
    std::cout << "\n请输入选择：";
}

bool Shop::buyItem(int index, Player& player) {
    if (index < 0 || index >= static_cast<int>(items.size())) {
        return false;
    }
    
    ShopItem& item = items[index];
    if (item.isOwned) {
        std::cout << "该物品已售罄！" << std::endl;
        return false;
    }
    
    if (player.gold < item.price) {
        std::cout << "金币不足！" << std::endl;
        return false;
    }
    
    player.gold -= item.price;
    
    switch (item.type) {
        case ShopItemType::EQUIPMENT:
            player.equip(item.equipment);
            std::cout << "购买了 " << item.name << " 并自动装备！" << std::endl;
            break;
            
        case ShopItemType::POTION:
            player.heal(item.healAmount);
            std::cout << "使用了 " << item.name << "，恢复了 " << item.healAmount << " HP" << std::endl;
            break;
            
        case ShopItemType::SKILL_BOOK:
            if (player.skills.size() < 4) {
                player.skills.push_back(item.skill);
                std::cout << "学会了技能：" << item.skill.name << std::endl;
            } else {
                std::cout << "技能栏已满！" << std::endl;
                player.gold += item.price;
                return false;
            }
            break;
    }
    
    item.isOwned = true;
    return true;
}

bool Shop::sellItem(int equipmentIndex, Player& player) {
    EquipmentSlot slot = static_cast<EquipmentSlot>(equipmentIndex - 100);
    if (equipmentIndex < 100 || equipmentIndex >= 100 + static_cast<int>(EquipmentSlot::COUNT)) {
        return false;
    }
    
    Equipment eq = player.getEquipment(slot);
    if (eq.id.empty()) {
        std::cout << "该装备槽位没有装备！" << std::endl;
        return false;
    }
    
    int sellPrice = static_cast<int>(calculatePrice(ShopItem{ShopItemType::EQUIPMENT, eq, "", 0, false, 0, 0, Skill{}}) * 0.5);
    player.gold += sellPrice;
    
    // Remove equipment (create empty one)
    Equipment empty;
    player.equip(empty);
    
    std::cout << "出售了 " << eq.name << "，获得 " << sellPrice << " 金币" << std::endl;
    return true;
}

const std::vector<ShopItem>& Shop::getItems() const {
    return items;
}
