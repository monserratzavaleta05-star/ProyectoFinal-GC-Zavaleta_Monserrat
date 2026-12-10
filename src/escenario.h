#ifndef ESCENARIO_H
#define ESCENARIO_H

#include "raylib.h"
#include "ajustes_juego.h"
#include "estructuras.h"

#define INICIO_CUARTO_VILLANO  (LARGO_PASILLO - 22.0f)  
#define POSICION_TV_X          (LARGO_PASILLO - 6.0f)   
#define ALTO_PARED             10.0f
#define Z_PARED                -3.0f                    
#define NUM_PLATAFORMAS        4

typedef struct
{
    Vector3 posicion;
    Vector3 tamano;
} Plataforma;

typedef struct
{
    Vector3 posicion;
} Pico;

typedef struct
{
    float ambiental;
    float difuso;
    float especular;
    float brillo;
} MaterialSimple;

extern Plataforma plataformas[NUM_PLATAFORMAS];
extern Pico picos[NUM_GRUPOS_PICOS];
extern Moneda *lista_monedas;
extern MaterialSimple material_villano;
extern MaterialSimple material_monse;
extern MaterialSimple material_escenario;

void cargar_escenario(void);
void liberar_escenario(void);

void crear_monedas(void);
void borrar_monedas(void);

BoundingBox obtener_caja_plataforma(int i);
BoundingBox obtener_caja_pico(int i);
BoundingBox obtener_caja_moneda(Moneda *moneda);
BoundingBox obtener_caja_limite_izquierdo(void);

void actualizar_luces(Vector3 posicion_camara, int tv_encendida);
void aplicar_material(MaterialSimple material);
Color calcular_luz(Vector3 punto, Vector3 normal, Color color);
void poner_vertice_con_luz(Vector3 punto, Vector3 normal, Color color, float u, float v);
void dibujar_cubo_con_luz(Vector3 centro, float ancho, float alto, float fondo, Color color);
Color calcular_color_con_luz(Vector3 punto, Color color);

void dibujar_escenario(void);
void dibujar_pantalla_tv(int tv_encendida);
void dibujar_haces_de_luz(void);

#endif
