#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#define PANTALLA_MENU       0
#define PANTALLA_CINEMATICA 1
#define PANTALLA_COMBATE    2
#define PANTALLA_PAUSA      3
#define PANTALLA_VICTORIA   4
#define PANTALLA_DERROTA    5

#define MAX_PILA 16
#define MAX_COLA 16

typedef struct {
    int datos[MAX_PILA];
    int top;
} PilaEstados;

typedef struct {
    int id;
    char escena[64];
} EventoEscena;

typedef struct {
    EventoEscena datos[MAX_COLA];
    int inicio;
    int final;
    int cantidad;
} ColaEventos;

typedef struct NodoObjetoTrampa {
    float x;
    float y;
    float z;
    int tipo;
    int activo;
    struct NodoObjetoTrampa *sig;
} NodoObjetoTrampa;

typedef struct NodoDialogo {
    char subtitulos[128];
    int persona_hablante;
    struct NodoDialogo *izq;
    struct NodoDialogo *der;
} NodoDialogo;

void pila_init(PilaEstados *p);
void pila_push(PilaEstados *p, int estado);
int pila_pop(PilaEstados *p);
int pila_top(PilaEstados *p);

void cola_init(ColaEventos *c);
void cola_encolar(ColaEventos *c, int id, const char *escena);
int cola_desencolar(ColaEventos *c, EventoEscena *salida);

NodoObjetoTrampa* lista_agregar(NodoObjetoTrampa *cabeza, float x, float y, float z, int tipo);
void lista_liberar(NodoObjetoTrampa *cabeza);

NodoDialogo* crear_nodo_dialogo(const char *subtitulos, int persona_hablante);
void liberar_dialogo(NodoDialogo *raiz);

#endif
