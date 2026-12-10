//todo lo que hace parte del villano en el juegp y forma parte de el 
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
//define la altura del villano basandose en lo que yo mido a tres veces mas q yo
#define ESCALA_VILLANO(TAMANO_VILLANO * ALTURA_MONSE / 1.9f)

typedef struct
{
    Vector3 posicion;          
    int expresion_actual;      
    float tiempo_expresion;    //tiempo en lo que mantiene una expresion
    float tiempo_sierra;       //cuanto tardara en tirar la siguiente sierra
    float tiempo_flotar;       //mantener al villano flottando
    int pelea_activa;          
} Villano;

extern Villano villano;
extern int vida_villano;

void cargar_villano(void); //grafo,textura y malla
void liberar_villano(void);
void reiniciar_villano(void); //reiniciar de todo a su posicion inicial

void cambiar_expresion_villano(int nueva); //guarda la expresion destino
void actualizar_morphing_villano(float dt);   // acerca los vértices al destino 
void actualizar_pelea_villano(float dt);   //flotar, sierras y expresiones 
void golpear_villano(void);   //yo le quito vida
BoundingBox obtener_caja_villano(void);   //caja de choque 
void dibujar_villano(Vector3 posicion, float escala);   //dibuja la cara con luz 
void dibujar_sierras(void);   // dibuja la lista de sierras 

#endif 

