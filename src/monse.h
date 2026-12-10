
#ifndef MONSE_H
#define MONSE_H

#include "raylib.h"

typedef struct
{
    Vector3 posicion;         
    Vector3 velocidad;
    int direccion;             
    float angulo_cuerpo;       
    float giro_cabeza;         
    int en_piso;               
    int corriendo;             
    float tiempo_animacion;    
    float tiempo_invencible;   
    float tiempo_golpe;        
    float espera_golpe;        
} Monse;

extern Monse monse;
extern int vida_monse;
extern int monedas_recogidas;

void cargar_monse(void);
void liberar_monse(void);
void reiniciar_monse(float x);

void mover_monse(float dt);
void animar_monse(float dt);
void dibujar_monse(void);

BoundingBox obtener_caja_monse(void);
BoundingBox obtener_caja_golpe(void);
int recibir_dano_monse(void);
void revisar_choque_con_picos(void);
void revisar_choque_con_monedas(void);

#endif
