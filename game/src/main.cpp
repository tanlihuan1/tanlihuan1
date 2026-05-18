#include <iostream>
#include "Game.hpp"
#include "LuaManager.hpp"

int main() {
    std::cout << "=== Roguelike Dungeon ===" << std::endl;
    std::cout << "控制说明:" << std::endl;
    std::cout << "  Enter - 开始游戏/返回菜单" << std::endl;
    std::cout << "  Space - 进入战斗/继续" << std::endl;
    std::cout << std::endl;
    
    try {
        Game game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
