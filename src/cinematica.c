#include <math.h>
#include "raylib.h"
#include "raymath.h"
#include "ajustes_juego.h"
#include "estructuras.h"
#include "cinematica.h"
#include "escenario.h"
#include "monse.h"
#include "villano.h"

ColaEscenas cola_escenas = { NULL, NULL };   
Escena escena_actual;
float tiempo_escena = 0.0f;
int fin_cinematica = 0;
int tv_encendida = 0;
Camera3D camara_cinematica = { 0 };
NodoDialogo *arbol_dialogo = NULL;           
NodoDialogo *nodo_dialogo = NULL;            /

#define CARA (Vector3){ POSICION_TV_X, 4.6f, 0.0f }   // determina dónde flota Billy 

// mostrara las escenas en orden por medio de una cola, son seis escenas
void llenar_cola_de_escenas(void)
{
    float tv = POSICION_TV_X;
    Vector3 c = CARA;
    
    meter_escena_en_cola(&cola_escenas, (Escena){ 1, (Vector3){ -1, 3.5f, 9 }, (Vector3){ 12, 3, 8 }, (Vector3){ 3, 1.8f, 0 }, (Vector3){ 9, 1.5f, 0 },
        "MONSE", "Donde estoy...? Hay alguien aqui?", EXPRESION_NEUTRO, NULL });
    meter_escena_en_cola(&cola_escenas, (Escena){ 2, (Vector3){ tv - 20, 2.5f, 6 }, (Vector3){ tv - 10, 2.5f, 6 }, (Vector3){ tv - 14, 1.6f, 0 }, (Vector3){ tv - 4, 1.6f, 0 },
        "MONSE", "Una television...?", EXPRESION_NEUTRO, NULL });
    meter_escena_en_cola(&cola_escenas, (Escena){ 3, (Vector3){ c.x, 4.8f, 12 }, (Vector3){ c.x, 4.6f, 8 }, c, c,
        "BILLY", "Hola, Monse... quiero jugar un juego.", EXPRESION_NEUTRO, NULL });
    meter_escena_en_cola(&cola_escenas, (Escena){ 4, c, c, c, c,
        "BILLY", "Anoche te divertiste mucho... ahora estas en mi casa y el camino esta lleno de trampas.", EXPRESION_FELIZ, NULL });
    meter_escena_en_cola(&cola_escenas, (Escena){ 5, (Vector3){ c.x, 4.7f, 9 }, (Vector3){ c.x, 4.6f, 8 }, c, c,
        "BILLY", "", EXPRESION_FELIZ, NULL });
    meter_escena_en_cola(&cola_escenas, (Escena){ 6, (Vector3){ tv - 12, 6, 22 }, (Vector3){ tv - 40, 9, 34 }, (Vector3){ tv - 6, 3, 0 }, (Vector3){ tv - 35, 3, 0 },
        "", "", EXPRESION_MALO, NULL });
}

// Crea el  de diálogo, dialogo entre monse y billy
void cargar_cinematica(void)
{
    arbol_dialogo = crear_nodo_dialogo("BILLY", "Dime, Monse... quieres jugar?", EXPRESION_FELIZ);
    arbol_dialogo->izquierdo = crear_nodo_dialogo("MONSE", "Si... no tengo opcion.", EXPRESION_FELIZ);
    arbol_dialogo->izquierdo->izquierdo = crear_nodo_dialogo("BILLY", "Buena eleccion.", EXPRESION_FELIZ);
    arbol_dialogo->derecho = crear_nodo_dialogo("MONSE", "Dejame salir!", EXPRESION_ENOJADO);
    arbol_dialogo->derecho->izquierdo = crear_nodo_dialogo("BILLY", "Nadie sale sin jugar.", EXPRESION_ENOJADO);
}

void liberar_cinematica(void)
{
    vaciar_cola(&cola_escenas);
    liberar_arbol_dialogo(arbol_dialogo);
}

// Acomoda a Monse y la cara de Billy al empezar cada escena 
void empezar_escena(void)
{
    tiempo_escena = 0.0f;
    cambiar_expresion_villano(escena_actual.expresion_villano);
    if (escena_actual.numero == 1) reiniciar_monse(6.0f);
    else if (escena_actual.numero == 2) reiniciar_monse(POSICION_TV_X - 16.0f);
    else reiniciar_monse(POSICION_TV_X - 6.0f);
    monse.angulo_cuerpo = (escena_actual.numero == 1) ? 20.0f : 70.0f;   
}

//iniciara la cinematica desde un inicio y tambien vuelve aqui cuando se le da reiniciar
void iniciar_cinematica(void)
{
    vaciar_cola(&cola_escenas);
    llenar_cola_de_escenas();
    sacar_escena_de_cola(&cola_escenas, &escena_actual);
    nodo_dialogo = arbol_dialogo;
    fin_cinematica = 0;
    reiniciar_villano();
    empezar_escena();
}

//movimiento de la camara mientras ocurre la escena
void mover_camara(float t)
{
    camara_cinematica.up = (Vector3){ 0, 1, 0 };
    camara_cinematica.fovy = FOV_PERSPECTIVA;
    camara_cinematica.projection = CAMERA_PERSPECTIVE;
    if (escena_actual.numero == 4)
    {
        float angulo = Lerp(-60.0f, 60.0f, t) * DEG2RAD;       
        camara_cinematica.position = (Vector3){ POSICION_TV_X + sinf(angulo) * 8.0f, 5.0f, cosf(angulo) * 8.0f };
        camara_cinematica.target = CARA;
    }
    else
    {
        camara_cinematica.position = Vector3Lerp(escena_actual.camara_inicio, escena_actual.camara_fin, t);
        camara_cinematica.target = Vector3Lerp(escena_actual.objetivo_inicio, escena_actual.objetivo_fin, t);
    }
}

//cree lo que sucede en la escena mientras pasan los segundos
void hacer_acciones_de_escena(float segundos)
{
    int n = escena_actual.numero;
    monse.corriendo = 0;
    monse.giro_cabeza = 0.0f;
    tv_encendida = 1;
    villano.posicion.y = 4.6f + sinf(segundos * 1.5f) * 0.3f;   // Billy flota 
    if (n == 1)
    {
        tv_encendida = 0;
        monse.giro_cabeza = sinf(segundos * 1.5f) * 50.0f;      // voltea a los lados 
    }
    if (n == 2)
    {
        monse.posicion.x = POSICION_TV_X - 16.0f + 10.0f * (segundos / DURACION_ESCENA);   // camina 
        monse.corriendo = 1;
        if (segundos < 6.0f) tv_encendida = 0;
        else if (segundos < 10.0f) tv_encendida = GetRandomValue(0, 1);   // parpadea y se enciende 
    }
    if ((n == 3 && segundos > 8.0f) || (n == 4 && segundos > 9.0f)) cambiar_expresion_villano(EXPRESION_MALO);
    if (n == 5 && nodo_dialogo == arbol_dialogo && segundos >= 3.0f)       // esperando respuesta 
    {
        if (IsKeyPressed(KEY_ONE)) nodo_dialogo = arbol_dialogo->izquierdo;
        if (IsKeyPressed(KEY_TWO)) nodo_dialogo = arbol_dialogo->derecho;
    }
    if (n == 5 && nodo_dialogo != arbol_dialogo && segundos > 9.0f)          // Billy contesta 
    {
        cambiar_expresion_villano(nodo_dialogo->izquierdo->expresion_villano);
    }
}

//mientras yo elijo una respuesta el tiempo se detendra 
void actualizar_cinematica(float dt)
{
    if (fin_cinematica) return;
    int esperando = (escena_actual.numero == 5 && nodo_dialogo == arbol_dialogo && tiempo_escena >= 3.0f);
    if (!esperando) tiempo_escena += dt;
    if (tiempo_escena >= DURACION_ESCENA)
    {
        if (sacar_escena_de_cola(&cola_escenas, &escena_actual)) empezar_escena();   // la siguiente de la COLA 
        else { fin_cinematica = 1; return; }
    }
    hacer_acciones_de_escena(tiempo_escena);
    animar_monse(dt);
    mover_camara(tiempo_escena / DURACION_ESCENA);
    actualizar_morphing_villano(dt);
}

///dibujara los subtitulos en un rectangulo medio negro en la parte de abajo
void dibujar_subtitulo(const char *quien, const char *texto)
{
    if (texto[0] == '\0') return;
    DrawRectangle(0, ALTO_VENTANA - 120, ANCHO_VENTANA, 120, (Color){ 0, 0, 0, 170 });
    DrawText(quien, 60, ALTO_VENTANA - 105, 24, TextIsEqual(quien, "BILLY") ? RED : PINK);
    DrawText(texto, 60, ALTO_VENTANA - 70, 24, RAYWHITE);
}

void dibujar_cinematica(void)
{
    int n = escena_actual.numero;
    ClearBackground((Color){ 12, 14, 20, 255 });
    BeginMode3D(camara_cinematica);                 
    actualizar_luces(camara_cinematica.position, tv_encendida);
    dibujar_escenario();
    dibujar_monse();
    if (n >= 3 || (n == 2 && tv_encendida)) dibujar_villano(villano.posicion, ESCALA_VILLANO);
    dibujar_pantalla_tv(tv_encendida);
    dibujar_haces_de_luz();
    EndMode3D();
    //proyecta camara ortografica
    if (n == 6) DrawText("QUE EMPIECE EL JUEGO", (ANCHO_VENTANA - MeasureText("QUE EMPIECE EL JUEGO", 80)) / 2, 140, 80, RED);
    if (n != 5) dibujar_subtitulo(escena_actual.quien_habla, escena_actual.subtitulo);
    else if (nodo_dialogo == arbol_dialogo)                        
    {
        dibujar_subtitulo(arbol_dialogo->quien_habla, arbol_dialogo->texto);
        if (tiempo_escena >= 3.0f)
        {
            DrawRectangle(380, 470, 520, 100, (Color){ 0, 0, 0, 200 });
            DrawText(TextFormat("[1] %s", arbol_dialogo->izquierdo->texto), 410, 488, 24, YELLOW);
            DrawText(TextFormat("[2] %s", arbol_dialogo->derecho->texto), 410, 528, 24, YELLOW);
        }
    }
    else if (tiempo_escena <= 9.0f) dibujar_subtitulo(nodo_dialogo->quien_habla, nodo_dialogo->texto);   
    else dibujar_subtitulo(nodo_dialogo->izquierdo->quien_habla, nodo_dialogo->izquierdo->texto);          
    DrawText("P pausa   R reiniciar   ENTER saltar   ESC menu", ANCHO_VENTANA - 490, 12, 18, GRAY);
}
