#include <iostream>
#include <sstream>
#include "Game.hpp"
#include "Constants.hpp"
#include "ResourceManager.hpp"

Game::Game() 
    : window(sf::VideoMode(Window::WIDTH, Window::HEIGHT), Window::TITLE, sf::Style::Close),
      state(GameState::MENU),
      rng(rd()) {
    
    window.setFramerateLimit(Window::FPS);
    
    // Initialize Lua
    LuaManager::getInstance().initialize();
    
    // Load default font
    try {
        ResourceManager::getInstance().loadFont("default", "assets/fonts/arial.ttf");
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
                    
                case GameState::PLAYING:
                    if (event.key.code == sf::Keyboard::Space) {
                        generateMonster();
                        enterBattle();
                    }
                    break;
                    
                case GameState::BATTLE:
                    if (event.key.code == sf::Keyboard::Space) {
                        state = GameState::PLAYING;
                        nextFloor();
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
        case GameState::PLAYING:
        case GameState::BATTLE:
            renderUI();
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
    state = GameState::PLAYING;
    std::cout << "游戏开始！当前层数：" << player.floor << std::endl;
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
    
    if (player.floor % Game::BOSS_FLOOR_INTERVAL == 0) {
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
        promptText.setString("按 Space 进入下一场战斗");
        promptText.setCharacterSize(28);
        promptText.setPosition(Window::WIDTH / 2 - 200, Window::HEIGHT / 2);
        window.draw(promptText);
    }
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
