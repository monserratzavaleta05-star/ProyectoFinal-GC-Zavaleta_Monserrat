#ifndef CINEMATICA_H
#define CINEMATICA_H

#include "raylib.h"

extern int fin_cinematica;          

void cargar_cinematica(void);
void liberar_cinematica(void);
void iniciar_cinematica(void);
void actualizar_cinematica(float dt);
void dibujar_cinematica(void);

#endif
