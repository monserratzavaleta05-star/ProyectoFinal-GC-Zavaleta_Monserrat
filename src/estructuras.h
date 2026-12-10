//aqui estan los prototipos de funciones o sea lista enlazada , pila y cola , el grafo se encyentra en el villano.c

#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <stdlib.h>   
#include "raylib.h"

#define MAX_PILA 10   
//lista enlazas para las monedas y las sierras

typedef struct Objeto
{
    Vector3 posicion;
    float giro;     //solo lo usara las sierras ya que estas giran nadams          
    struct Objeto *sig;
} Objeto;

typedef struct
{
    int datos[MAX_PILA];
    int tope;              
} PilaEstados;
//datos utilizados para crear la escena y es el struct de la cola
typedef struct Escena
{
    int numero;                                  
    Vector3 camara_inicio;         
    Vector3 camara_fin;            
    Vector3 objetivo_inicio;       
    Vector3 objetivo_fin;          
    const char *quien_habla;       
    const char *subtitulo;         
    int expresion_villano;         
    struct Escena *sig;            
} Escena;

typedef struct
{
    Escena *frente;
    Escena *final;
} ColaEscenas;

//estructura del arbol de dialogo
typedef struct NodoDialogo
{
    const char *quien_habla;
    const char *texto;
    int expresion_villano;          
    struct NodoDialogo *izquierdo;
    struct NodoDialogo *derecho;
} NodoDialogo;

Objeto *agregar_a_lista(Objeto *lista, Vector3 posicion);
Objeto *quitar_de_lista(Objeto *lista, Objeto *quitar);
Objeto *borrar_lista(Objeto *lista);

void meter_estado_en_pila(PilaEstados *pila, int estado);   
int  sacar_estado_de_pila(PilaEstados *pila);               
int  ver_estado_actual(PilaEstados *pila);                  

void meter_escena_en_cola(ColaEscenas *cola, Escena datos);
int  sacar_escena_de_cola(ColaEscenas *cola, Escena *salida);  
void vaciar_cola(ColaEscenas *cola);

NodoDialogo *crear_nodo_dialogo(const char *quien_habla, const char *texto, int expresion_villano);
void liberar_arbol_dialogo(NodoDialogo *raiz);

#endif

