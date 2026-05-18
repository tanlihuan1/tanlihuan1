# Roguelike Dungeon Game

基于设计文档实现的无尽模式肉鸽小游戏，使用 C++17 + SFML + Lua 开发。

## 功能特性

### 已实现的核心系统

1. **无尽模式**
   - 无限层数挑战
   - 每层 5 个房间（普通 + 精英 + BOSS）
   - 难度随层数递增

2. **角色成长系统**
   - 等级系统（30+ 级）
   - 属性成长（HP、攻击、防御等）
   - 升级自动回复生命

3. **装备系统**
   - 8 个装备部位
   - 5 种品质（普通/优秀/稀有/史诗/传说）
   - 随机词条生成
   - 特殊效果（吸血、穿透、连击等）

4. **怪物系统**
   - 动态难度缩放（基于玩家等级和装备）
   - 3 种怪物类型（普通/精英/BOSS）
   - 随机战利品掉落

5. **战斗系统**
   - 回合制自动战斗
   - 伤害计算公式（含暴击、防御）
   - 战斗日志

6. **Lua 脚本配置**
   - 游戏平衡参数配置
   - 数值公式可调节

## 技术栈

- **底层引擎**: C++17
- **图形库**: SFML 2.5+
- **脚本语言**: Lua 5.3+
- **构建系统**: CMake 3.10+

## 构建说明

### 依赖安装

#### Ubuntu/Debian
```bash
sudo apt-get install libsfml-dev liblua5.3-dev cmake g++
```

#### macOS
```bash
brew install sfml lua cmake
```

#### Windows (使用 vcpkg)
```bash
vcpkg install sfml lua:x64-windows
```

### 编译项目

```bash
cd roguelike-game
mkdir build && cd build
cmake ..
make -j4
```

### 运行游戏

```bash
./roguelike-game
```

## 游戏操作

| 按键 | 功能 |
|------|------|
| Enter | 开始游戏 / 返回菜单 |
| Space | 进入战斗 / 继续 |

## 项目结构

```
roguelike-game/
├── CMakeLists.txt          # 构建配置
├── include/                # 头文件
│   ├── Constants.hpp       # 常量定义
│   ├── Game.hpp            # 游戏主类
│   ├── Player.hpp          # 玩家类
│   ├── Monster.hpp         # 怪物类
│   ├── Equipment.hpp       # 装备类
│   ├── BattleSystem.hpp    # 战斗系统
│   ├── ResourceManager.hpp # 资源管理
│   └── LuaManager.hpp      # Lua 管理器
├── src/                    # 源文件
│   ├── main.cpp            # 主入口
│   ├── Game.cpp            # 游戏逻辑
│   ├── Player.cpp          # 玩家实现
│   ├── Monster.cpp         # 怪物实现
│   ├── Equipment.cpp       # 装备实现
│   ├── BattleSystem.cpp    # 战斗实现
│   ├── ResourceManager.cpp # 资源管理
│   └── LuaManager.cpp      # Lua 实现
├── lua/                    # Lua 脚本
│   └── config.lua          # 游戏配置
└── assets/                 # 资源文件
    ├── fonts/              # 字体
    └── sprites/            # 精灵图
```

## 数值公式

### 怪物强度计算
```
怪物属性 = 基础值 × (1 + 玩家平均装备等级 × 0.1) × (1 + 玩家等级 × 0.05) × (1 + (层数 -1) × 0.03)
```

### 伤害计算
```
基础伤害 = 攻击力 - 防御/2
暴击判定 = 随机 < 暴击率？暴击伤害：1.0
最终伤害 = 基础伤害 × 暴击判定 × 随机波动 (0.9-1.1)
```

### 升级经验
```
1-2 级：100
2-3 级：200
3-5 级：300/级
5-10 级：400/级
10-20 级：500/级
20-30 级：600/级
30+ 级：前一级×1.2
```

## 扩展开发

### 添加新装备效果

在 `lua/config.lua` 中添加：

```lua
function getSpecialEffects()
    return {
        "吸血", "穿透", "连击", "反击", "雷霆", "冰霜",
        "你的新效果"  -- 添加新效果
    }
end
```

### 调整数值平衡

修改 `lua/config.lua` 中的 `GameConfig` 表：

```lua
GameConfig = {
    floorDifficultyMultiplier = 0.03,  -- 调整层数难度
    equipmentDifficultyMultiplier = 0.1, -- 调整装备影响
    -- ...
}
```

### 添加新怪物类型

1. 在 `include/Monster.hpp` 中添加枚举值
2. 在 `src/Monster.cpp` 中实现倍率
3. 在 `Game::generateMonster()` 中添加生成逻辑

## 后续开发计划

- [ ] 商店系统
- [ ] 技能系统
- [ ] 多职业支持
- [ ] 天赋树系统
- [ ] 存档/读档
- [ ] 更丰富的图形效果
- [ ] 音效和背景音乐

## 许可证

MIT License
