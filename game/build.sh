#!/bin/bash

# Roguelike Game Build Script
# 用法: ./build.sh [debug|release|clean|run]

set -e

BUILD_TYPE="${1:-debug}"
BUILD_DIR="build"

case "$BUILD_TYPE" in
    clean)
        echo "Cleaning build directory..."
        rm -rf "$BUILD_DIR"
        echo "Clean complete."
        exit 0
        ;;
    run)
        if [ ! -d "$BUILD_DIR" ]; then
            echo "Build directory not found. Building first..."
            "$0" debug
        fi
        echo "Running game..."
        cd "$BUILD_DIR"
        ./roguelike-game
        exit 0
        ;;
    debug|release)
        ;;
    *)
        echo "Unknown build type: $BUILD_TYPE"
        echo "Usage: $0 [debug|release|clean|run]"
        exit 1
        ;;
esac

echo "Building Roguelike Game ($BUILD_TYPE mode)..."

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

if [ "$BUILD_TYPE" = "debug" ]; then
    cmake -DCMAKE_BUILD_TYPE=Debug ..
else
    cmake -DCMAKE_BUILD_TYPE=Release ..
fi

cmake --build . -j"$(nproc)"

echo ""
echo "Build complete!"
echo "Executable: $BUILD_DIR/roguelike-game"
echo ""
echo "Run the game with: $0 run"
