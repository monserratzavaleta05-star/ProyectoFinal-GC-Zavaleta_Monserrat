#ifndef VILLANO_H
#define VILLANO_H

#include "raylib.h"
#include "ajustes_juego.h"
#include "estructuras.h"

#define EXPRESION_NEUTRO   0
#define EXPRESION_FELIZ    1
#define EXPRESION_ENOJADO  2
#define EXPRESION_TRISTE   3
#define EXPRESION_MALO     4

#define ESCALA_VILLANO(TAMANO_VILLANO * ALTURA_MONSE / 1.9f)

typedef struct
{
    Vector3 posicion;          
    int expresion_actual;      
    float tiempo_expresion;    
    float tiempo_sierra;       
    float tiempo_flotar;       
    int pelea_activa;          
} Villano;

extern Villano villano;
extern int vida_villano;
extern Sierra *lista_sierras;

void cargar_villano(void);
void liberar_villano(void);
void reiniciar_villano(void);

void cambiar_expresion_villano(int nueva);
void poner_expresion_un_momento(int expresion);
void actualizar_morphing_villano(float dt);
void actualizar_pelea_villano(float dt);

void lanzar_sierra(void);
void mover_sierras(float dt);
void borrar_todas_las_sierras(void);
void golpear_villano(void);

BoundingBox obtener_caja_villano(void);
void dibujar_villano(Vector3 posicion, float escala);
void dibujar_sierras(void);

#endif
