#pragma once

#include <lua.hpp>
#include <string>

class LuaManager {
public:
    static LuaManager& getInstance();
    
    // Initialize Lua state
    void initialize();
    void shutdown();
    
    // Execute scripts
    bool executeFile(const std::string& filename);
    bool executeString(const std::string& code);
    
    // Get Lua state
    lua_State* getState() const;
    
    // Register C++ functions to Lua
    void registerFunction(const char* name, lua_CFunction func);
    
private:
    LuaManager();
    ~LuaManager();
    LuaManager(const LuaManager&) = delete;
    LuaManager& operator=(const LuaManager&) = delete;
    
    lua_State* L;
};
