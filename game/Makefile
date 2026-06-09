# Roguelike Game Makefile
# 用法: make [debug|release|clean|run]

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./include -I/usr/include/lua5.3

# Debug/Release flags
DEBUG_FLAGS = -g -O0 -DDEBUG
RELEASE_FLAGS = -O2 -DNDEBUG

# Libraries
LIBS = -lsfml-system -lsfml-window -lsfml-graphics -lsfml-audio -llua5.3

# Source files
SRCS = src/main.cpp \
       src/Game.cpp \
       src/Player.cpp \
       src/Monster.cpp \
       src/Equipment.cpp \
       src/BattleSystem.cpp \
       src/ResourceManager.cpp \
       src/LuaManager.cpp \
       src/Shop.cpp \
       src/Skills.cpp \
       src/SaveSystem.cpp \
       src/ClassSystem.cpp \
       src/TalentSystem.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Target executable
TARGET = roguelike-game

# Build directory
BUILD_DIR = build

# Default target
all: debug

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: $(BUILD_DIR)/$(TARGET)
	@echo "Debug build complete!"
	@echo "Run with: make run"

# Release build
release: CXXFLAGS += $(RELEASE_FLAGS)
release: $(BUILD_DIR)/$(TARGET)
	@echo "Release build complete!"
	@echo "Run with: ./$(BUILD_DIR)/$(TARGET)"

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Link executable
$(BUILD_DIR)/$(TARGET): $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS) $(LIBS)
	@echo "Copying assets..."
	@cp -r lua $(BUILD_DIR)/ 2>/dev/null || true
	@cp -r assets $(BUILD_DIR)/ 2>/dev/null || true

# Compile source files
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the game
run: $(BUILD_DIR)/$(TARGET)
	@echo "Running game..."
	cd $(BUILD_DIR) && ./$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
	rm -f src/*.o
	@echo "Clean complete!"

# Rebuild
rebuild: clean all

# Help
help:
	@echo "Roguelike Game Build System"
	@echo ""
	@echo "Targets:"
	@echo "  make          - Build in debug mode (default)"
	@echo "  make debug    - Build in debug mode with symbols"
	@echo "  make release  - Build in release mode with optimizations"
	@echo "  make run      - Build and run the game"
	@echo "  make clean    - Remove all build artifacts"
	@echo "  make rebuild  - Clean and rebuild"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "Dependencies:"
	@echo "  - SFML 2.5+ (system, window, graphics, audio)"
	@echo "  - Lua 5.3+"

.PHONY: all debug release clean rebuild run help
