#ifndef VILLANO_H
#define VILLANO_H

#include "raylib.h"

void villano_grafo_init(void);
void villano_mostrar_expresion(int estado);
void villano_golpeado(int frames);
void villano_actualizar_golpe(void);
int villano_esta_golpeado(void);
void villano_reiniciar_expresion(void);
void villano_dibujar(Vector3 posicion, float escala, int modo_solido);
void villano_liberar_memoria(void);

#endif
