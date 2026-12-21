#!/usr/bin/env bash
# Linux build + run script for the 3D Car Simulation.
# Requires: g++ (C++20), libglfw3-dev, OpenGL drivers.
#   Install deps once:  sudo apt-get install -y libglfw3-dev
#
# Usage:
#   ./build-linux.sh        # build only (incremental)
#   ./build-linux.sh run    # build then run
set -e

cd "$(dirname "$0")/Project1"

if ! pkg-config --exists glfw3; then
    echo "ERROR: GLFW not found. Run:  sudo apt-get install -y libglfw3-dev"
    exit 1
fi

# Compile a source file only if it changed (incremental build).
compile() {  # $1 = source, $2 = object, $3 = compiler
    if [ ! -f "$2" ] || [ "$1" -nt "$2" ]; then
        echo "  compiling $1 ..."
        "$3" -std=c++20 -c "$1" -I include -o "$2"
    else
        echo "  up-to-date: $1"
    fi
}

echo "[1/2] Building (first build takes ~15s because of miniaudio; later builds are instant)..."
compile main.cpp     main.o     g++
compile car.cpp      car.o      g++
compile renderer.cpp renderer.o g++
compile world.cpp    world.o    g++
if [ ! -f glad.o ] || [ src/glad.c -nt glad.o ]; then
    echo "  compiling src/glad.c ..."
    gcc -std=c11 -c src/glad.c -I include -o glad.o
else
    echo "  up-to-date: src/glad.c"
fi

echo "[2/2] Linking..."
g++ -std=c++20 main.o car.o renderer.o world.o glad.o -o Project1 \
    $(pkg-config --libs glfw3) -lGL -ldl -lpthread -lm

echo ""
echo "Build succeeded ->  ./Project1/Project1"

if [ "$1" = "run" ]; then
    echo "Launching (full screen). Press  Esc  to quit."
    echo "Controls: W/S accelerate/brake, A/D steer, Space handbrake, C camera, T day/night, L lights, R restart."
    ./Project1
    echo "Exited."
fi
