#include <iostream>
#include <filesystem>
#include <iomanip>
#include "SaveSystem.hpp"

namespace fs = std::filesystem;

SaveSystem& SaveSystem::getInstance() {
    static SaveSystem instance;
    return instance;
}

bool SaveSystem::saveGame(const Player& player, const std::string& slot) {
    try {
        // Create saves directory if not exists
        fs::create_directories(saveDirectory);
        
        std::string filepath = saveDirectory + slot;
        std::ofstream file(filepath, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "无法创建存档文件：" << filepath << std::endl;
            return false;
        }
        
        // Convert player to save data
        GameSaveData data = playerToData(player);
        
        // Write magic number (save format version)
        const std::string magic = "RGLK_SAVE_V1";
        file.write(magic.c_str(), magic.size());
        
        // Write basic data
        file.write(reinterpret_cast<const char*>(&data.level), sizeof(data.level));
        file.write(reinterpret_cast<const char*>(&data.exp), sizeof(data.exp));
        file.write(reinterpret_cast<const char*>(&data.expToNextLevel), sizeof(data.expToNextLevel));
        file.write(reinterpret_cast<const char*>(&data.floor), sizeof(data.floor));
        file.write(reinterpret_cast<const char*>(&data.gold), sizeof(data.gold));
        file.write(reinterpret_cast<const char*>(&data.gems), sizeof(data.gems));
        file.write(reinterpret_cast<const char*>(&data.souls), sizeof(data.souls));
        
        // Write attributes
        file.write(reinterpret_cast<const char*>(&data.attributes), sizeof(data.attributes));
        
        // Write equipment
        int equipmentCount = data.equipment.size();
        file.write(reinterpret_cast<const char*>(&equipmentCount), sizeof(equipmentCount));
        for (const auto& eq : data.equipment) {
            int idLen = eq.id.size();
            int nameLen = eq.name.size();
            file.write(reinterpret_cast<const char*>(&idLen), sizeof(idLen));
            file.write(eq.id.c_str(), idLen);
            file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
            file.write(eq.name.c_str(), nameLen);
            file.write(reinterpret_cast<const char*>(&eq.slot), sizeof(eq.slot));
            file.write(reinterpret_cast<const char*>(&eq.quality), sizeof(eq.quality));
            file.write(reinterpret_cast<const char*>(&eq.level), sizeof(eq.level));
            file.write(reinterpret_cast<const char*>(&eq.floorDropped), sizeof(eq.floorDropped));
        }
        
        // Write skills
        int skillCount = data.skills.size();
        file.write(reinterpret_cast<const char*>(&skillCount), sizeof(skillCount));
        for (const auto& skill : data.skills) {
            int idLen = skill.id.size();
            int nameLen = skill.name.size();
            file.write(reinterpret_cast<const char*>(&idLen), sizeof(idLen));
            file.write(skill.id.c_str(), idLen);
            file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
            file.write(skill.name.c_str(), nameLen);
            file.write(reinterpret_cast<const char*>(&skill.cooldown), sizeof(skill.cooldown));
            file.write(reinterpret_cast<const char*>(&skill.damageMultiplier), sizeof(skill.damageMultiplier));
        }
        
        file.close();
        std::cout << "游戏已保存：" << slot << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "保存失败：" << e.what() << std::endl;
        return false;
    }
}

bool SaveSystem::loadGame(Player& player, const std::string& slot) {
    try {
        std::string filepath = saveDirectory + slot;
        std::ifstream file(filepath, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "存档文件不存在：" << filepath << std::endl;
            return false;
        }
        
        // Read and verify magic number
        char magic[13];
        file.read(magic, 13);
        std::string magicStr(magic, 13);
        if (magicStr != "RGLK_SAVE_V1") {
            std::cerr << "存档格式不正确" << std::endl;
            return false;
        }
        
        GameSaveData data;
        
        // Read basic data
        file.read(reinterpret_cast<char*>(&data.level), sizeof(data.level));
        file.read(reinterpret_cast<char*>(&data.exp), sizeof(data.exp));
        file.read(reinterpret_cast<char*>(&data.expToNextLevel), sizeof(data.expToNextLevel));
        file.read(reinterpret_cast<char*>(&data.floor), sizeof(data.floor));
        file.read(reinterpret_cast<char*>(&data.gold), sizeof(data.gold));
        file.read(reinterpret_cast<char*>(&data.gems), sizeof(data.gems));
        file.read(reinterpret_cast<char*>(&data.souls), sizeof(data.souls));
        
        // Read attributes
        file.read(reinterpret_cast<char*>(&data.attributes), sizeof(data.attributes));
        
        // Read equipment
        int equipmentCount;
        file.read(reinterpret_cast<char*>(&equipmentCount), sizeof(equipmentCount));
        for (int i = 0; i < equipmentCount; i++) {
            int idLen, nameLen;
            file.read(reinterpret_cast<char*>(&idLen), sizeof(idLen));
            std::string id(idLen, '\0');
            file.read(&id[0], idLen);
            file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
            std::string name(nameLen, '\0');
            file.read(&name[0], nameLen);
            
            GameSaveData::EquipmentData eqData;
            eqData.id = id;
            eqData.name = name;
            file.read(reinterpret_cast<char*>(&eqData.slot), sizeof(eqData.slot));
            file.read(reinterpret_cast<char*>(&eqData.quality), sizeof(eqData.quality));
            file.read(reinterpret_cast<char*>(&eqData.level), sizeof(eqData.level));
            file.read(reinterpret_cast<char*>(&eqData.floorDropped), sizeof(eqData.floorDropped));
            data.equipment.push_back(eqData);
        }
        
        // Read skills
        int skillCount;
        file.read(reinterpret_cast<char*>(&skillCount), sizeof(skillCount));
        for (int i = 0; i < skillCount; i++) {
            int idLen, nameLen;
            file.read(reinterpret_cast<char*>(&idLen), sizeof(idLen));
            std::string id(idLen, '\0');
            file.read(&id[0], idLen);
            file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
            std::string name(nameLen, '\0');
            file.read(&name[0], nameLen);
            
            GameSaveData::SkillData skillData;
            skillData.id = id;
            skillData.name = name;
            file.read(reinterpret_cast<char*>(&skillData.cooldown), sizeof(skillData.cooldown));
            file.read(reinterpret_cast<char*>(&skillData.damageMultiplier), sizeof(skillData.damageMultiplier));
            data.skills.push_back(skillData);
        }
        
        file.close();
        
        // Apply save data to player
        dataToPlayer(data, player);
        
        std::cout << "游戏已加载：" << slot << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "加载失败：" << e.what() << std::endl;
        return false;
    }
}

bool SaveSystem::hasSave(const std::string& slot) const {
    std::string filepath = saveDirectory + slot;
    return fs::exists(filepath);
}

bool SaveSystem::deleteSave(const std::string& slot) {
    try {
        std::string filepath = saveDirectory + slot;
        if (fs::exists(filepath)) {
            fs::remove(filepath);
            std::cout << "存档已删除：" << slot << std::endl;
            return true;
        }
        return false;
    } catch (const std::exception& e) {
        std::cerr << "删除失败：" << e.what() << std::endl;
        return false;
    }
}

std::string SaveSystem::getSaveInfo(const std::string& slot) const {
    std::string filepath = saveDirectory + slot;
    if (!fs::exists(filepath)) {
        return "存档不存在";
    }
    
    try {
        std::ifstream file(filepath, std::ios::binary);
        if (!file.is_open()) {
            return "无法读取存档";
        }
        
        // Skip magic number
        file.seekg(13, std::ios::beg);
        
        // Read basic info
        int level, floor, gold;
        file.read(reinterpret_cast<char*>(&level), sizeof(level));
        file.seekg(sizeof(int) * 3, std::ios::cur);  // Skip exp, expToNextLevel
        file.read(reinterpret_cast<char*>(&floor), sizeof(floor));
        file.read(reinterpret_cast<char*>(&gold), sizeof(gold));
        
        std::ostringstream oss;
        oss << "等级：" << level << " | 层数：" << floor << " | 金币：" << gold;
        return oss.str();
        
    } catch (const std::exception& e) {
        return "存档损坏";
    }
}

std::vector<std::string> SaveSystem::listSaves() const {
    std::vector<std::string> saves;
    
    try {
        if (fs::exists(saveDirectory)) {
            for (const auto& entry : fs::directory_iterator(saveDirectory)) {
                if (entry.path().extension() == ".dat") {
                    saves.push_back(entry.path().filename().string());
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "列出存档失败：" << e.what() << std::endl;
    }
    
    return saves;
}

GameSaveData SaveSystem::playerToData(const Player& player) const {
    GameSaveData data;
    
    // Basic info
    data.level = player.level;
    data.exp = player.exp;
    data.expToNextLevel = player.expToNextLevel;
    data.floor = player.floor;
    data.gold = player.gold;
    data.gems = player.gems;
    data.souls = player.souls;
    
    // Attributes
    data.attributes = player.attributes;
    
    // Equipment
    for (int i = 0; i < static_cast<int>(EquipmentSlot::COUNT); i++) {
        EquipmentSlot slot = static_cast<EquipmentSlot>(i);
        Equipment eq = player.getEquipment(slot);
        if (!eq.id.empty()) {
            GameSaveData::EquipmentData eqData;
            eqData.id = eq.id;
            eqData.name = eq.name;
            eqData.slot = static_cast<int>(slot);
            eqData.quality = static_cast<int>(eq.quality);
            eqData.level = eq.level;
            eqData.floorDropped = eq.floorDropped;
            data.equipment.push_back(eqData);
        }
    }
    
    // Skills
    for (const auto& skill : player.skills) {
        GameSaveData::SkillData skillData;
        skillData.id = skill.id;
        skillData.name = skill.name;
        skillData.cooldown = skill.cooldown;
        skillData.damageMultiplier = skill.damageMultiplier;
        data.skills.push_back(skillData);
    }
    
    return data;
}

void SaveSystem::dataToPlayer(const GameSaveData& data, Player& player) const {
    // Basic info
    player.level = data.level;
    player.exp = data.exp;
    player.expToNextLevel = data.expToNextLevel;
    player.floor = data.floor;
    player.gold = data.gold;
    player.gems = data.gems;
    player.souls = data.souls;
    
    // Attributes
    player.attributes = data.attributes;
    
    // Equipment
    player.equipment.clear();
    for (const auto& eqData : data.equipment) {
        Equipment eq;
        eq.id = eqData.id;
        eq.name = eqData.name;
        eq.quality = static_cast<EquipmentQuality>(eqData.quality);
        eq.level = eqData.level;
        eq.floorDropped = eqData.floorDropped;
        
        EquipmentSlot slot = static_cast<EquipmentSlot>(eqData.slot);
        player.equipment[slot] = eq;
    }
    player.recalculateStats();
    
    // Skills
    player.skills.clear();
    for (const auto& skillData : data.skills) {
        Skill skill;
        skill.id = skillData.id;
        skill.name = skillData.name;
        skill.cooldown = skillData.cooldown;
        skill.damageMultiplier = skillData.damageMultiplier;
        player.skills.push_back(skill);
    }
}
