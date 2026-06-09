#include <iostream>
#include <sstream>
#include "Game.hpp"
#include "Constants.hpp"
#include "ResourceManager.hpp"
#include "LuaManager.hpp"
#include "SaveSystem.hpp"

Game::Game() 
    : window(sf::VideoMode(Window::WIDTH, Window::HEIGHT), Window::TITLE, sf::Style::Close),
      state(GameState::MENU),
      rng(rd()) {
    
    window.setFramerateLimit(Window::FPS);
    
    // Initialize Lua
    LuaManager::getInstance().initialize();
    
    // Load default font
    try {
        ResourceManager::getInstance().loadFont("default", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
        font = ResourceManager::getInstance().getFont("default");
    } catch (...) {
        // If font loading fails, use default system font
    }
    
    // Initialize UI text
    titleText.setFont(font);
    titleText.setString("Roguelike Dungeon");
    titleText.setCharacterSize(48);
    titleText.setPosition(Window::WIDTH / 2 - 200, 100);
    
    floorText.setFont(font);
    floorText.setCharacterSize(24);
    floorText.setPosition(20, 20);
    
    levelText.setFont(font);
    levelText.setCharacterSize(24);
    levelText.setPosition(20, 50);
    
    hpText.setFont(font);
    hpText.setCharacterSize(24);
    hpText.setPosition(20, 80);
    
    expText.setFont(font);
    expText.setCharacterSize(24);
    expText.setPosition(20, 110);
}

Game::~Game() {
    LuaManager::getInstance().shutdown();
}

void Game::run() {
    while (window.isOpen()) {
        handleEvents();
        update(1.0f / Window::FPS);
        render();
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (event.type == sf::Event::KeyPressed) {
            switch (state) {
                case GameState::MENU:
                    if (event.key.code == sf::Keyboard::Enter) {
                        initGame();
                    }
                    break;
                    
                case GameState::CLASS_SELECT:
                    if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num6) {
                        int classIndex = event.key.code - sf::Keyboard::Num1;
                        const auto& classes = ClassSystem::getInstance().getAllClasses();
                        if (classIndex < static_cast<int>(classes.size())) {
                            player.characterClass = classes[classIndex].id;
                            selectClass();
                        }
                    }
                    break;
                    
                case GameState::PLAYING:
                    if (event.key.code == sf::Keyboard::Space) {
                        generateMonster();
                        enterBattle();
                    } else if (event.key.code == sf::Keyboard::P) {
                        // Save game
                        saveGame();
                    } else if (event.key.code == sf::Keyboard::L) {
                        // Load game prompt
                        loadGame();
                    }
                    break;
                    
                case GameState::BATTLE:
                    if (event.key.code == sf::Keyboard::Space) {
                        state = GameState::PLAYING;
                        nextFloor();
                    }
                    break;
                    
                case GameState::SHOP:
                    if (event.key.code == sf::Keyboard::Num0) {
                        exitShop();
                    } else if (event.key.code == sf::Keyboard::R) {
                        // Refresh shop
                        shop.generateInventory(player.floor, rng);
                        std::cout << "商店已刷新！" << std::endl;
                    } else if (event.key.code >= sf::Keyboard::Num1 && event.key.code <= sf::Keyboard::Num9) {
                        int index = event.key.code - sf::Keyboard::Num1;
                        shop.buyItem(index, player);
                        saveGame();
                    } else if (event.key.code == sf::Keyboard::L) {
                        // Load game prompt
                        loadGame();
                    }
                    break;
                    
                case GameState::GAME_OVER:
                    if (event.key.code == sf::Keyboard::Enter) {
                        state = GameState::MENU;
                    }
                    break;
                    
                default:
                    break;
            }
        }
    }
}

void Game::update(float deltaTime) {
    // Update game logic here if needed
}

void Game::render() {
    window.clear(sf::Color(30, 30, 30));
    
    switch (state) {
        case GameState::MENU:
            renderMenu();
            break;
        case GameState::CLASS_SELECT:
            renderClassSelection();
            break;
        case GameState::PLAYING:
        case GameState::BATTLE:
            renderUI();
            break;
        case GameState::SHOP:
            renderUI();
            renderShop();
            break;
        case GameState::GAME_OVER:
            showGameOver();
            break;
        default:
            break;
    }
    
    window.display();
}

void Game::initGame() {
    player.reset();
    player.classSelected = false;
    state = GameState::CLASS_SELECT;
    std::cout << "请选择职业 (按 1-6 键):" << std::endl;
}

void Game::selectClass() {
    player.classSelected = true;
    TalentSystem::getInstance().initializeTree(player.characterClass, player.level);
    state = GameState::PLAYING;
    
    ClassInfo info = ClassSystem::getInstance().getClassInfo(player.characterClass);
    std::cout << "选择职业：" << info.name << " - " << info.description << std::endl;
    
    // Apply starting skills
    for (const auto& skillId : info.startingSkills) {
        ExtendedSkill extSkill = SkillDatabase::getInstance().getSkill(skillId);
        if (!extSkill.id.empty()) {
            // Convert ExtendedSkill to Skill
            Skill skill;
            skill.id = extSkill.id;
            skill.name = extSkill.name;
            skill.description = extSkill.description;
            skill.cooldown = extSkill.cooldown;
            skill.damageMultiplier = extSkill.damageMultiplier;
            skill.isPassive = (extSkill.type == SkillType::PASSIVE);
            player.skills.push_back(skill);
            std::cout << "习得技能：" << skill.name << std::endl;
        }
    }
    
    player.recalculateStats();
}

void Game::nextFloor() {
    player.floor++;
    std::cout << "进入第 " << player.floor << " 层" << std::endl;
}

void Game::generateMonster() {
    currentMonster = Monster();
    
    // Determine monster type
    std::uniform_int_distribution<int> typeDist(0, 100);
    int roll = typeDist(rng);
    
    if (player.floor % GameSettings::BOSS_FLOOR_INTERVAL == 0) {
        currentMonster.type = MonsterType::BOSS;
        currentMonster.name = "第" + std::to_string(player.floor) + "层 BOSS";
    } else if (roll < 10) {
        currentMonster.type = MonsterType::ELITE;
        currentMonster.name = "精英怪物";
    } else {
        currentMonster.type = MonsterType::NORMAL;
        currentMonster.name = "普通怪物";
    }
    
    // Scale to player
    currentMonster.scaleToPlayer(player.level, player.getAverageEquipmentLevel(), player.floor);
}

void Game::enterBattle() {
    state = GameState::BATTLE;
    
    BattleResult result = battleSystem.startBattle(player, currentMonster, rng);
    
    if (result.playerWon) {
        std::cout << "战斗胜利！获得经验：" << result.expGained 
                  << ", 金币：" << result.goldGained << std::endl;
        
        player.gainExp(result.expGained);
        player.gold += result.goldGained;
        
        // Equip loot if better
        for (const auto& item : result.lootDropped) {
            std::cout << "获得装备：" << item.name << std::endl;
            // Auto-equip if better (simplified)
            player.equip(item);
        }
        
        // Auto-save after battle
        SaveSystem::getInstance().saveGame(player, "save1.dat");
        
        // Enter shop after battle
        if (player.gold >= 50) {
            std::cout << "\n是否进入商店？(按 Space 进入，按其他键继续)" << std::endl;
            // For now, auto-enter shop if player has enough gold
            enterShop();
        }
    } else {
        std::cout << "战斗失败！" << std::endl;
        state = GameState::GAME_OVER;
    }
}

void Game::handleBattleResult(const BattleResult& result) {
    // Handled in enterBattle
}

void Game::showGameOver() {
    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setString("游戏结束\n层数：" + std::to_string(player.floor) + 
                          "\n等级：" + std::to_string(player.level) +
                          "\n按 Enter 返回主菜单");
    gameOverText.setCharacterSize(36);
    gameOverText.setPosition(Window::WIDTH / 2 - 200, Window::HEIGHT / 2 - 100);
    
    window.draw(gameOverText);
}

void Game::enterShop() {
    state = GameState::SHOP;
    shop.generateInventory(player.floor, rng);
    std::cout << "\n===== 进入商店 =====" << std::endl;
    shop.displayUI(player);
}

void Game::exitShop() {
    state = GameState::PLAYING;
    std::cout << "离开商店，准备进入下一层..." << std::endl;
    nextFloor();
}

void Game::saveGame() {
    SaveSystem& saveSystem = SaveSystem::getInstance();
    std::string slot = "save1.dat";
    
    if (saveSystem.saveGame(player, slot)) {
        std::cout << "游戏已保存到：" << slot << std::endl;
    } else {
        std::cout << "保存失败！" << std::endl;
    }
}

void Game::loadGame() {
    SaveSystem& saveSystem = SaveSystem::getInstance();
    std::string slot = "save1.dat";
    
    if (saveSystem.hasSave(slot)) {
        std::cout << "发现存档：" << saveSystem.getSaveInfo(slot) << std::endl;
        std::cout << "按 L 加载此存档，按其他键取消" << std::endl;
        // For now, auto-load
        if (saveSystem.loadGame(player, slot)) {
            state = GameState::PLAYING;
            std::cout << "游戏已加载！当前层数：" << player.floor << std::endl;
        }
    } else {
        std::cout << "暂无存档" << std::endl;
    }
}

void Game::renderUI() {
    // Update UI text
    std::ostringstream floorStream, levelStream, hpStream, expStream;
    
    floorStream << "层数：" << player.floor;
    floorText.setString(floorStream.str());
    
    levelStream << "等级：" << player.level;
    levelText.setString(levelStream.str());
    
    hpStream << "生命：" << player.getEffectiveHp() << "/" << player.getEffectiveHp();
    hpText.setString(hpStream.str());
    
    expStream << "经验：" << player.exp << "/" << player.expToNextLevel;
    expText.setString(expStream.str());
    
    // Draw UI
    window.draw(floorText);
    window.draw(levelText);
    window.draw(hpText);
    window.draw(expText);
    
    // Draw battle info
    if (state == GameState::BATTLE) {
        sf::Text battleText;
        battleText.setFont(font);
        battleText.setString("战斗中...\n按 Space 继续");
        battleText.setCharacterSize(32);
        battleText.setPosition(Window::WIDTH / 2 - 150, Window::HEIGHT / 2);
        window.draw(battleText);
    }
    
    // Draw continue prompt
    if (state == GameState::PLAYING) {
        sf::Text promptText;
        promptText.setFont(font);
        promptText.setString("按 Space 进入下一场战斗 | P:保存 | L:读档");
        promptText.setCharacterSize(28);
        promptText.setPosition(Window::WIDTH / 2 - 250, Window::HEIGHT / 2);
        window.draw(promptText);
    }
}

void Game::renderClassSelection() {
    float startY = 50;
    float itemY = startY;
    
    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("=== 选择职业 ===");
    title.setCharacterSize(36);
    title.setPosition(Window::WIDTH / 2 - 150, itemY);
    itemY += 50;
    window.draw(title);
    
    // Class list
    const auto& classes = ClassSystem::getInstance().getAllClasses();
    sf::Text classText;
    classText.setFont(font);
    classText.setCharacterSize(22);
    
    for (size_t i = 0; i < classes.size(); i++) {
        const auto& cls = classes[i];
        std::ostringstream oss;
        oss << (i + 1) << ". " << cls.name << " - " << cls.description;
        if (player.characterClass == cls.id) {
            oss << " [已选择]";
        }
        classText.setString(oss.str());
        classText.setPosition(Window::WIDTH / 2 - 300, itemY);
        window.draw(classText);
        itemY += 30;
    }
    
    itemY += 20;
    
    // Help text
    sf::Text helpText;
    helpText.setFont(font);
    helpText.setString("按 1-6 键选择职业");
    helpText.setCharacterSize(20);
    helpText.setPosition(Window::WIDTH / 2 - 150, itemY);
    window.draw(helpText);
}

void Game::renderShop() {
    float startY = 100;
    float itemY = startY;
    
    // Title
    sf::Text shopTitle;
    shopTitle.setFont(font);
    shopTitle.setString("=== 商店 ===");
    shopTitle.setCharacterSize(30);
    shopTitle.setPosition(Window::WIDTH / 2 - 100, itemY);
    itemY += 35;
    window.draw(shopTitle);
    
    // Player gold
    sf::Text goldText;
    goldText.setFont(font);
    goldText.setString("金币：" + std::to_string(player.gold));
    goldText.setCharacterSize(22);
    goldText.setPosition(Window::WIDTH / 2 - 100, itemY);
    itemY += 25;
    window.draw(goldText);
    itemY += 15;
    
    // Shop items
    sf::Text itemsText;
    itemsText.setFont(font);
    itemsText.setCharacterSize(20);
    
    const auto& shopItems = shop.getItems();
    for (size_t i = 0; i < shopItems.size() && i < 5; i++) {
        const auto& item = shopItems[i];
        if (item.isOwned) continue;
        
        std::ostringstream itemStream;
        itemStream << (i + 1) << ". " << item.name << " - " << item.price << "G";
        itemsText.setString(itemStream.str());
        itemsText.setPosition(Window::WIDTH / 2 - 150, itemY);
        window.draw(itemsText);
        itemY += 22;
    }
    
    itemY += 10;
    
    // Help text
    sf::Text helpText;
    helpText.setFont(font);
    helpText.setString("1-5: 购买 | 0: 离开 | R: 刷新");
    helpText.setCharacterSize(18);
    helpText.setPosition(Window::WIDTH / 2 - 150, itemY);
    window.draw(helpText);
}

void Game::renderMenu() {
    window.draw(titleText);
    
    sf::Text startText;
    startText.setFont(font);
    startText.setString("按 Enter 开始游戏");
    startText.setCharacterSize(32);
    startText.setPosition(Window::WIDTH / 2 - 150, Window::HEIGHT / 2);
    window.draw(startText);
}
