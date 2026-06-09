-- 游戏平衡配置文件
-- Game Balance Configuration

GameConfig = {
    -- 基础经验值
    baseExp = 100,
    
    -- 层数难度系数
    floorDifficultyMultiplier = 0.03,
    
    -- 装备难度系数
    equipmentDifficultyMultiplier = 0.1,
    
    -- 玩家等级系数
    playerLevelMultiplier = 0.05,
    
    -- 怪物类型倍率
    monsterTypeMultipliers = {
        normal = { hp = 1.0, attack = 1.0 },
        elite = { hp = 3.0, attack = 1.5 },
        boss = { hp = 10.0, attack = 2.0 }
    },
    
    -- 装备品质掉落率
    equipmentDropRates = {
        common = 0.50,      -- 白色
        uncommon = 0.30,    -- 绿色
        rare = 0.15,        -- 蓝色
        epic = 0.04,        -- 紫色
        legendary = 0.01    -- 橙色
    },
    
    -- 房间类型概率
    roomTypes = {
        normal = 0.60,
        elite = 0.30,
        boss = 0.10
    }
}

-- 升级经验曲线
function calculateExpForLevel(level)
    if level <= 2 then return 100 end
    if level <= 3 then return 200 end
    if level <= 5 then return 300 end
    if level <= 10 then return 400 end
    if level <= 20 then return 500 end
    if level <= 30 then return 600 end
    return math.floor(600 * math.pow(1.2, level - 30))
end

-- 计算怪物强度
function calculateMonsterStrength(playerLevel, avgEquipLevel, floor)
    local baseMultiplier = (1 + avgEquipLevel * GameConfig.equipmentDifficultyMultiplier) * 
                          (1 + playerLevel * GameConfig.playerLevelMultiplier)
    local floorMultiplier = 1 + (floor - 1) * GameConfig.floorDifficultyMultiplier
    return baseMultiplier * floorMultiplier
end

-- 获取装备属性池
function getStatPool()
    return {
        { name = "attack", min = 5, max = 20, isPercentage = false },
        { name = "hp", min = 50, max = 200, isPercentage = false },
        { name = "defense", min = 2, max = 10, isPercentage = false },
        { name = "critRate", min = 0.1, max = 0.5, isPercentage = true },
        { name = "critDamage", min = 0.2, max = 1.0, isPercentage = true },
        { name = "attackSpeed", min = 0.1, max = 0.5, isPercentage = true },
        { name = "dodge", min = 0.05, max = 0.25, isPercentage = true }
    }
end

-- 特殊效果池
function getSpecialEffects()
    return {
        "吸血", "穿透", "连击", "反击", "雷霆", "冰霜"
    }
end

print("Game configuration loaded!")
