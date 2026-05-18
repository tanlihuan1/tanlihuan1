cmake_minimum_required(VERSION 3.10)
project(roguelike-game VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# SFML
find_package(SFML 2.5 COMPONENTS system window graphics network audio REQUIRED)

# Lua
find_package(Lua 5.3 REQUIRED)

# Source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Monster.cpp
    src/Equipment.cpp
    src/BattleSystem.cpp
    src/ResourceManager.cpp
    src/LuaManager.cpp
)

# Header files
set(HEADERS
    include/Game.hpp
    include/Player.hpp
    include/Monster.hpp
    include/Equipment.hpp
    include/BattleSystem.hpp
    include/ResourceManager.hpp
    include/LuaManager.hpp
    include/Constants.hpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${LUA_INCLUDE_DIR}
)

# Link libraries
target_link_libraries(${PROJECT_NAME}
    sfml-system
    sfml-window
    sfml-graphics
    sfml-audio
    ${LUA_LIBRARIES}
)

# Copy Lua scripts to build directory
file(COPY ${CMAKE_SOURCE_DIR}/lua DESTINATION ${CMAKE_BINARY_DIR})

# Copy assets
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
