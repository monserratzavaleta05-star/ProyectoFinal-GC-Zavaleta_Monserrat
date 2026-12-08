# BILLY BILLY - Casa Embrujada 

Aplicacion en lenguaje C con raylib** y OpenGL muestra el rostro del villano y un personaje principal, ambientado en una casa embrujada

## Estructura 

- `src/`: Codigo fuente  (`main.c`, `estructuras.h`, `estructuras.c`, `villano.h`, `villano.c`).
- `assets/`: Recursos (imagen).
- `doc/`: Documentacion del proyecto.
- `bin/`: Ejecutable .


## Requisitos y Dependencias

- Compilador Clang en macOS.
- Biblioteca raylib instalada (`brew install raylib` en macOS ).
- `pkg-config`.

## Instrucciones de Compilacion y Ejecucion

### En macOS (se usa Homebrew)
```bash
mkdir -p bin
gcc src/main.c src/estructuras.c src/villano.c -o bin/billy_billy $(pkg-config --cflags --libs raylib) -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm
./bin/billy_billy
```


## Controles del Sistema


| :--- | :--- |
| `[1]` (Menu) | Iniciar  historia |
| `[2]` (Menu) | Iniciar partida  |
| `[W][A][S][D]` / Mover al personaje  |
| `[ESPACIO]` | Saltar |
| `[F]`  Atacar al villano |
| `[+]` / `[-]` | Aumentar o disminuir intensidad de la luz  |
| `[V]` | Alternar camara entre Proyeccion Perspectiva y Ortografica |
| `[1]` - `[5]` - Cambiar expresion facial del villano |
| `[M]`  modo solido y alambrico |
| `[P]` | Pausar / Reanudar |
| `[R]` | Reiniciar partida |
| `[C]` | ir directamente al combate |
