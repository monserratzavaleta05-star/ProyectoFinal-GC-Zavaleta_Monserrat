#!/bin/bash
cd "$(dirname "$0")/.."


if command -v pkg-config >/dev/null 2>&1 && pkg-config --exists raylib; then
    RAYLIB_FLAGS="$(pkg-config --cflags --libs raylib)"
else
    RAYLIB_FLAGS="-I/opt/homebrew/include -L/opt/homebrew/lib -lraylib"
fi

clang src/*.c -o build/billy_billy \
    $RAYLIB_FLAGS \
    -framework IOKit -framework Cocoa -framework OpenGL

# ejecuta el juego
if [ $? -eq 0 ]; then
    ./build/billy_billy
fi

