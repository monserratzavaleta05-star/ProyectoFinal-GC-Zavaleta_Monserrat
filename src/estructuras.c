#include <stdlib.h>
#include "estructuras.h"

Moneda *agregar_moneda_a_lista(Moneda *lista, Vector3 posicion)
{
    Moneda *nueva = (Moneda *)malloc(sizeof(Moneda));
    if (nueva == NULL) 
      return lista;       
    nueva->posicion = posicion;
    nueva->sig = lista;
    return nueva;
}

Moneda *quitar_moneda_de_lista(Moneda *lista, Moneda *quitar)
{
    if (lista == NULL) 
      return NULL;
    if (lista == quitar)                    
    {
        Moneda *siguiente = lista->sig;
        free(lista);
        return siguiente;
    }
    Moneda *actual = lista;
    while (actual->sig != NULL && actual->sig != quitar)
    {
        actual = actual->sig;
    }
    if (actual->sig == quitar)              
    {
        actual->sig = quitar->sig;
        free(quitar);
    }
    return lista;
}

Moneda *borrar_lista_de_monedas(Moneda *lista)
{
    while (lista != NULL)
    {
        Moneda *siguiente = lista->sig;
        free(lista);
        lista = siguiente;
    }
    return NULL;
}

Sierra *agregar_sierra_a_lista(Sierra *lista, Vector3 posicion)
{
    Sierra *nueva = (Sierra *)malloc(sizeof(Sierra));
    if (nueva == NULL) 
      return lista;
    nueva->posicion = posicion;
    nueva->giro = 0.0f;
    nueva->sig = lista;
    return nueva;
}

Sierra *quitar_sierra_de_lista(Sierra *lista, Sierra *quitar)
{
    if (lista == NULL)
      return NULL;
    if (lista == quitar)
    {
        Sierra *siguiente = lista->sig;
        free(lista);
        return siguiente;
    }
    Sierra *actual = lista;
    while (actual->sig != NULL && actual->sig != quitar)
    {
        actual = actual->sig;
    }
    if (actual->sig == quitar)
    {
        actual->sig = quitar->sig;
        free(quitar);
    }
    return lista;
}

Sierra *borrar_lista_de_sierras(Sierra *lista)
{
    while (lista != NULL)
    {
        Sierra *siguiente = lista->sig;
        free(lista);
        lista = siguiente;
    }
    return NULL;
}

void iniciar_pila(PilaEstados *pila)
{
    pila->tope = 0;
}

void meter_estado_en_pila(PilaEstados *pila, int estado)
{
    if (pila->tope < MAX_PILA)          
    {
        pila->datos[pila->tope] = estado;
        pila->tope++;
    }
}

int sacar_estado_de_pila(PilaEstados *pila)
{
    if (pila->tope <= 1)                
    {
        return pila->datos[0];
    }
    pila->tope--;
    return pila->datos[pila->tope];
}

int ver_estado_actual(PilaEstados *pila)
{
    return pila->datos[pila->tope - 1];
}

int ver_estado_anterior(PilaEstados *pila)
{
    if (pila->tope < 2) 
      return pila->datos[0];
    return pila->datos[pila->tope - 2];
}


void iniciar_cola(ColaEscenas *cola)
{
    cola->frente = NULL;
    cola->final = NULL;
    cola->cantidad = 0;
}

void meter_escena_en_cola(ColaEscenas *cola, Escena datos)
{
    Escena *nueva = (Escena *)malloc(sizeof(Escena));
    if (nueva == NULL) 
      return;
    *nueva = datos;
    nueva->sig = NULL;

    if (cola->final == NULL)            
    {
        cola->frente = nueva;
    }
    else
    {
        cola->final->sig = nueva;
    }
    cola->final = nueva;
    cola->cantidad++;
}

int sacar_escena_de_cola(ColaEscenas *cola, Escena *salida)
{
    if (cola->frente == NULL) 
        return 0;  

    Escena *primera = cola->frente;
    *salida = *primera;
    cola->frente = primera->sig;
    if (cola->frente == NULL) cola->final = NULL;
    free(primera);
    cola->cantidad--;
    return 1;
}

void vaciar_cola(ColaEscenas *cola)
{
    Escena basura;
    while (sacar_escena_de_cola(cola, &basura))
    {
        
    }
}

NodoDialogo *crear_nodo_dialogo(const char *quien_habla, const char *texto, int expresion_villano)
{
    NodoDialogo *nodo = (NodoDialogo *)malloc(sizeof(NodoDialogo));
    if (nodo == NULL) 
      return NULL;
    nodo->quien_habla = quien_habla;
    nodo->texto = texto;
    nodo->expresion_villano = expresion_villano;
    nodo->izquierdo = NULL;
    nodo->derecho = NULL;
    return nodo;
}

void liberar_arbol_dialogo(NodoDialogo *raiz)
{
    if (raiz == NULL)
      return;
    liberar_arbol_dialogo(raiz->izquierdo);
    liberar_arbol_dialogo(raiz->derecho);
    free(raiz);
}
