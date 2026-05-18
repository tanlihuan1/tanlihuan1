#include "LuaManager.hpp"
#include <iostream>

LuaManager::LuaManager() : L(nullptr) {}

LuaManager::~LuaManager() {
    shutdown();
}

LuaManager& LuaManager::getInstance() {
    static LuaManager instance;
    return instance;
}

void LuaManager::initialize() {
    L = luaL_newstate();
    luaL_openlibs(L);
}

void LuaManager::shutdown() {
    if (L) {
        lua_close(L);
        L = nullptr;
    }
}

bool LuaManager::executeFile(const std::string& filename) {
    if (!L) return false;
    
    if (luaL_loadfile(L, filename.c_str()) || lua_pcall(L, 0, 0, 0)) {
        std::cerr << "Lua error: " << lua_tostring(L, -1) << std::endl;
        lua_pop(L, 1);
        return false;
    }
    return true;
}

bool LuaManager::executeString(const std::string& code) {
    if (!L) return false;
    
    if (luaL_loadstring(L, code.c_str()) || lua_pcall(L, 0, 0, 0)) {
        std::cerr << "Lua error: " << lua_tostring(L, -1) << std::endl;
        lua_pop(L, 1);
        return false;
    }
    return true;
}

lua_State* LuaManager::getState() const {
    return L;
}

void LuaManager::registerFunction(const char* name, lua_CFunction func) {
    if (!L) return;
    
    lua_pushcfunction(L, func);
    lua_setglobal(L, name);
}
