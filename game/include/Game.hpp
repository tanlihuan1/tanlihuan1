#pragma once

#include <SFML/Graphics.hpp>
#include <random>
#include "Player.hpp"
#include "Monster.hpp"
#include "BattleSystem.hpp"
#include "Shop.hpp"
#include "Skills.hpp"
#include "SaveSystem.hpp"
#include "ClassSystem.hpp"
#include "TalentSystem.hpp"

enum class GameState {
    MENU,
    CLASS_SELECT,
    PLAYING,
    BATTLE,
    SHOP,
    GAME_OVER
};

class Game {
public:
    Game();
    ~Game();
    
    // Main game loop
    void run();
    
private:
    // SFML components
    sf::RenderWindow window;
    sf::Font font;
    
    // Game state
    GameState state;
    Player player;
    BattleSystem battleSystem;
    Shop shop;
    
    // Random number generation
    std::random_device rd;
    std::mt19937 rng;
    
    // Current monster
    Monster currentMonster;
    
    // UI elements
    sf::Text titleText;
    sf::Text floorText;
    sf::Text levelText;
    sf::Text hpText;
    sf::Text expText;
    
    // Methods
    void handleEvents();
    void update(float deltaTime);
    void render();
    
    // Game states
    void initGame();
    void nextFloor();
    void generateMonster();
    void enterBattle();
    void handleBattleResult(const BattleResult& result);
    void showGameOver();
    void enterShop();
    void exitShop();
    void saveGame();
    void loadGame();
    void selectClass();
    void renderClassSelection();
    
    // UI rendering
    void renderUI();
    void renderBattleUI();
    void renderMenu();
    void renderShop();
};
