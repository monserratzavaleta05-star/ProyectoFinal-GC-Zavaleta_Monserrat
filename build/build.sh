#!/usr/bin/env bash
set -e

mkdir -p ../bin

if [[ "$(uname)" == "Darwin" ]]; then
    if command -v pkg-config >/dev/null 2>&1 && pkg-config --exists raylib; then
        gcc -Wall -Wextra ../src/main.c ../src/estructuras.c ../src/villano.c \
            $(pkg-config --cflags --libs raylib) \
            -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo \
            -lm -o ../bin/billy_billy
    else
        BREW_PREFIX="$(brew --prefix raylib 2>/dev/null || echo /opt/homebrew/opt/raylib)"
        gcc -Wall -Wextra -I"$BREW_PREFIX/include" -L"$BREW_PREFIX/lib" \
            ../src/main.c ../src/estructuras.c ../src/villano.c \
            -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo \
            -lm -o ../bin/billy_billy
    fi
else
    gcc -Wall -Wextra ../src/main.c ../src/estructuras.c ../src/villano.c \
        -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o ../bin/billy_billy
fi

echo "se compiló correctamente: ../bin/billy_billy"
