# Billy Billy

Juego de plataformas en 2.5D  hecho en C con raylib.

Monse despierta después de una fiesta en una casa abandonada en la cual ve una televisión vieja se enciende y aparece Billy, un muñeco de terror que quiere jugar un juego para lograr escapar, Monse tiene que cruzar un pasillo lleno de picos y vencerlo.

## Estructura del repositorio

```
billy_billy/
├── src/          Código fuente (.c y .h)
├── assets/       Texturas 
├── doc/          Diagramas y lista de requisitos
├── build/        build.sh 
└── README.md
```

## 1. Clonar

```bash
git clone <URL-DEL-REPOSITORIO>
cd billy_billy
```

## 2. Instalar dependencias 

```bash
brew install raylib pkg-config
```

## 3. Compilar y ejecutar

Solo la primera vez, dale permiso de ejecución al script:

```bash
chmod +x build/build.sh
```

`chmod +x` marca el archivo como "ejecutable". Sin ese permiso, macOS responde `permission denied`.

Después, cada vez que quieras compilar y jugar:

```bash
./build/build.sh
```

El script compila todos los `.c` de `src/` con `clang` y raylib, y abre el juego. Para jugar sin recompilar, usa `./build/billy_billy`.

## Controles

| Dónde | Tecla | Acción |
|---|---|---|
| Menú | Flechas arriba / abajo | 
| Menú | ENTER | Elegir |
| Cinemática | P | Pausar / reanudar |
| Cinemática | R | Reiniciar la cinemática |
| Cinemática | ENTER | Saltar al juego |
| Cinemática | 1 / 2 | Elegir respuesta (escena 5) |
| Cinemática | ESC | Regresar al menú |
| Juego | A / D o flechas | Moverse |
| Juego | ESPACIO | Saltar |
| Juego | J | Golpear |
| Juego | P | Pausar / reanudar |
| Juego | O | Cambiar cámara perspectiva / ortográfica |
| Juego | ESC | Regresar al menú |
| Victoria | ENTER | Regresar al menú |
| Game Over | ENTER / ESC | Reintentar / regresar al menú |

## Archivos de código

| Archivo | Qué hace |
|---|---|
| `src/main.c` | Ventana, ciclo principal, máquina de estados con pila, cámara del juego |
| `src/monse.c` | Monse modelo principal, movimiento, salto, animación y choques |
| `src/villano.c` | Rostro del villano grafo, malla, normales, textura, expresiones y sierras |
| `src/escenario.c` | Pasillo, plataformas, picos, monedas, TV, texturas, luces y materiales |
| `src/cinematica.c` | Escenas en cola, cámara, subtítulos y árbol de diálogo |
| `src/estructuras.c` | Lista, pila, cola y árbol |
