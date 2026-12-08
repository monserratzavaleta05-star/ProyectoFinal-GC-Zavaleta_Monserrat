# ProyectoFinal-GC-Zavaleta_Monserrat
Repositorio donde se encontrara todo lo de mi proyecto

# BILLY BILLY ------ Casa Embrujada 

Videojuego  en lenguaje C con Raylib y **rlgl**, dentro de una casa embrujada con dos niveles donde la protagonista debe recolectar monedas, esquivar trampas y derrotar al villano final.

## Estructura del Repositorio

```text
├── src/
│   ├── main.c          # cámara, escena 3D, iluminación, cinemática 
│   ├── villano.c       # Grafo del villano, expresiones, flechas
│   ├── villano.h       # Prototipos del villano
│   ├── estructuras.c   # Implementación de estructura de datos
│   └── estructuras.h   # funciones de estructuras de datos
├── build/
│   └── build.sh        # Script de compilación para macOS
├── assets/             # Recursos visuales / capturas de apoyo
├── doc/                # documento del proyecto
└── README.md
```


## Controles

### Menú Principal
* **`[1]`**: Iniciar la historia.
* **`[2]`**: Iniciar partida .
* **`[ESC]`**: Salir del programa.

### Cinemática
* **`[P]`**: Pausar / Reanudar.
* **`[R]`**: Reiniciar  desde el inicio.
* **`[C]`**: Saltar cinemática y entrar a combate.

### Combate y Exploración
* **`[W][A][S][D]`** o **Flechas**: Mover a la protagonista.
* **`[ESPACIO]`**: Saltar.
* **`[F]`** o **Clic Izquierdo**: Golpear al villano.
* **`[+]` / `[-]`**: Aumentar o disminuir intensidad de la luz focal.
* **`[1]` - `[5]`**: Cambiar expresión facial del villano .
* **`[M]`**: Alternar modo sólido / alámbrico del villano.
* **`[P]`**: Pausar partida.
* **`[R]`**: Reiniciar partida en pantalla de Victoria o Derrota.
