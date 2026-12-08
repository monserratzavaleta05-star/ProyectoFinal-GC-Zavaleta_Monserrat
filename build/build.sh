#!/bin/bash
set -e
mkdir -p bin
gcc src/main.c src/villano.c src/estructuras.c -o bin/billy_billy \
    $(pkg-config --cflags --libs raylib) \
    -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm
echo "Compilacion exitosa: ./bin/billy_billy"
