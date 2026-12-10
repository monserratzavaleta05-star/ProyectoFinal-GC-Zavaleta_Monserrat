#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <stdlib.h>   
#include "raylib.h"

#define MAX_PILA 10   

typedef struct Moneda
{
    Vector3 posicion;
    struct Moneda *sig;
} Moneda;

typedef struct Sierra
{
    Vector3 posicion;
    float giro;               
    struct Sierra *sig;
} Sierra;

typedef struct
{
    int datos[MAX_PILA];
    int tope;              
} PilaEstados;

typedef struct Escena
{
    int numero;                    
    float duracion;                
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
    int cantidad;
} ColaEscenas;

typedef struct NodoDialogo
{
    const char *quien_habla;
    const char *texto;
    int expresion_villano;          
    struct NodoDialogo *izquierdo;
    struct NodoDialogo *derecho;
} NodoDialogo;

Moneda *agregar_moneda_a_lista(Moneda *lista, Vector3 posicion);
Moneda *quitar_moneda_de_lista(Moneda *lista, Moneda *quitar);
Moneda *borrar_lista_de_monedas(Moneda *lista);

Sierra *agregar_sierra_a_lista(Sierra *lista, Vector3 posicion);
Sierra *quitar_sierra_de_lista(Sierra *lista, Sierra *quitar);
Sierra *borrar_lista_de_sierras(Sierra *lista);

void iniciar_pila(PilaEstados *pila);
void meter_estado_en_pila(PilaEstados *pila, int estado);   
int  sacar_estado_de_pila(PilaEstados *pila);               
int  ver_estado_actual(PilaEstados *pila);                  
int  ver_estado_anterior(PilaEstados *pila);                

void iniciar_cola(ColaEscenas *cola);
void meter_escena_en_cola(ColaEscenas *cola, Escena datos);
int  sacar_escena_de_cola(ColaEscenas *cola, Escena *salida);  
void vaciar_cola(ColaEscenas *cola);

NodoDialogo *crear_nodo_dialogo(const char *quien_habla, const char *texto, int expresion_villano);
void liberar_arbol_dialogo(NodoDialogo *raiz);

#endif

