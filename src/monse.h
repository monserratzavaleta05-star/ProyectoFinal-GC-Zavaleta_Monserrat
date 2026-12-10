//creacion del personaje principal o sea yo, todos las funciones de lo que le sucede a mi avatar
#ifndef MONSE_H
#define MONSE_H

#include "raylib.h"

typedef struct
{
    Vector3 posicion;         //posicion de los pies
    Vector3 velocidad_y;       //para el salto 
    int direccion;             //derecha o izquierda
    float angulo_cuerpo;       //giro del cuerpo en y
    float giro_cabeza;         //escena donde gira la cabeza
    int en_piso;               
    int corriendo;             
    float tiempo_animacion;    //reloj
    float tiempo_invencible;   // parpadeo
    float tiempo_golpe;        //que golpea al villano
    float espera_golpe;        //tiempo en lo que vuelve a pegar 
} Monse;

extern Monse monse;
extern int vida_monse;
extern int monedas_recogidas;

void cargar_monse(void); //textura del topsito
void liberar_monse(void);
void reiniciar_monse(float x);

void mover_monse(float dt);  //teclas
void animar_monse(float dt);
void dibujar_monse(void);  //dibujarme

BoundingBox obtener_caja_monse(void); //cuerpo caja
int recibir_dano_monse(void);
void revisar_choque_con_picos(void); //quitar vida
void revisar_choque_con_monedas(void); //sumar las monedas recogidas

#endif
