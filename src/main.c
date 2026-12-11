/*
 tiene presente ventana, ciclo principal y máquina de estados con PILA
 (MENU, CINEMATICA, JUEGO, PAUSA, VICTORIA, DERROTA), cámara del juego y HUD.
 */
#include "raylib.h"         
#include "ajustes_juego.h"   
#include "estructuras.h"     
#include "escenario.h"      
#include "monse.h"          
#include "villano.h"         
#include "cinematica.h"      

#define ESTADO_MENU        0   
#define ESTADO_CINEMATICA  1
#define ESTADO_JUEGO       2
#define ESTADO_PAUSA       3
#define ESTADO_VICTORIA    4
#define ESTADO_DERROTA     5

PilaEstados pila_estados = { { 0 }, 0 };   
int opcion_menu = 0;                       
int quiere_salir = 0;                      
Camera3D camara = { 0 };                

// Escribe un texto centrado 
void dibujar_texto_centrado(const char *texto, int y, int tamano, Color color)
{
    DrawText(texto, (ANCHO_VENTANA - MeasureText(texto, tamano)) / 2, y, tamano, color);   //ancho en pixeles 
}

// Saca estados de la pila  hasta que arriba quede el MENU 
void regresar_al_menu(void)
{
    while (ver_estado_actual(&pila_estados) != ESTADO_MENU) sacar_estado_de_pila(&pila_estados);
}

// La cámara sigue a Monse en X, siempre de lado 
void mover_camara_juego(void)
{
    float x = monse.posicion.x + 3.0f;                 // un poco adelante de Monse para ver lo que viene 
    if (x < 6.0f) x = 6.0f;                            // no ver detrás de la pared del inicio 
    if (x > POSICION_TV_X - 7.0f || villano.pelea_activa) x = POSICION_TV_X - 7.0f;   //en la pelea se ve todo el cuarto 
    camara.target = (Vector3){ x, 2.8f, 0.0f };        // a dónde ve
    camara.position = (Vector3){ x, ALTURA_CAMARA, DISTANCIA_CAMARA };   // dónde está
}

// Empieza el juego desde el inicio del nivel se usa al entrar y al reintentar 
void reiniciar_nivel(void)
{
    reiniciar_monse(2.0f);                     // Monse al inicio del pasillo 
    vida_monse = VIDAS_MONSE;                  // vidas completas 
    monedas_recogidas = 0;
    crear_monedas();                           // vuelve a llenar la lista de monedas 
    reiniciar_villano();                       // vida del villano, expresión y borra las sierras 
    camara.up = (Vector3){ 0, 1, 0 };          
    camara.fovy = FOV_PERSPECTIVA;             
    camara.projection = CAMERA_PERSPECTIVE;
    mover_camara_juego();
}

// en el Menú flechas para moverse y ENTER para elegir 
void actualizar_menu(void)
{
    if (IsKeyPressed(KEY_DOWN)) opcion_menu = (opcion_menu + 1) % 3;   
    if (IsKeyPressed(KEY_UP)) opcion_menu = (opcion_menu + 2) % 3;    
    if (!IsKeyPressed(KEY_ENTER)) return;                              // si no apretó ENTER, no hay más que hacer 
    if (opcion_menu == 0) { iniciar_cinematica(); meter_estado_en_pila(&pila_estados, ESTADO_CINEMATICA); }   
    if (opcion_menu == 1) { reiniciar_nivel(); meter_estado_en_pila(&pila_estados, ESTADO_JUEGO); }          
    if (opcion_menu == 2) quiere_salir = 1;
}

// Cinemática que mostrara P pausa, ESC menú, R reinicia, ENTER pasa al juego 
void actualizar_estado_cinematica(void)
{
    if (IsKeyPressed(KEY_P))
     { 
     meter_estado_en_pila(&pila_estados, ESTADO_PAUSA);
      return;
       }   
    if (IsKeyPressed(KEY_ESCAPE)) {
     regresar_al_menu();
     return;
 }
    if (IsKeyPressed(KEY_R)) iniciar_cinematica();       // vuelve a la escena 1 
    actualizar_cinematica(GetFrameTime());               
    if (IsKeyPressed(KEY_ENTER) || fin_cinematica)
    {
        reiniciar_nivel();
        meter_estado_en_pila(&pila_estados, ESTADO_JUEGO);   // la pila queda MENU > CINEMATICA > JUEGO 
    }
}

// teclas, movimiento de Monse, choques, villano, cámara y si ganó o perdió 
void actualizar_juego(void)
{
    float dt = GetFrameTime();                                                                
    if (IsKeyPressed(KEY_P)) {
     meter_estado_en_pila(&pila_estados, ESTADO_PAUSA);
      return;
       }   // PUSH de PAUSA 
    if (IsKeyPressed(KEY_ESCAPE)) { 
        regresar_al_menu();
         return;
         }
    // O para perspectiva u ortográfica 
    if (IsKeyPressed(KEY_O))
    {
        if (camara.projection == CAMERA_PERSPECTIVE) { camara.projection = CAMERA_ORTHOGRAPHIC; camara.fovy = ALTO_VISTA_ORTOGRAFICA; }   
        else { camara.projection = CAMERA_PERSPECTIVE; camara.fovy = FOV_PERSPECTIVA; }                                              
    }
    mover_monse(dt);                     // teclas A/D, ESPACIO, J + gravedad + choques con paredes y plataformas 
    animar_monse(dt);                    // relojes de animación, parpadeo y golpe 
    revisar_choque_con_picos();          // si toca picos pierde 1 de vida 
    revisar_choque_con_monedas();        // si toca monedas las quita de la lista y suma 
    if (monse.posicion.x > INICIO_CUARTO_VILLANO) villano.pelea_activa = 1;   // la pelea empieza directo al entrar al cuarto 
    actualizar_morphing_villano(dt);     // la cara se acerca poco a poco a su expresión 
    if (villano.pelea_activa) actualizar_pelea_villano(dt);   // sierras y expresiones 
    mover_camara_juego();
    if (vida_villano <= 0) meter_estado_en_pila(&pila_estados, ESTADO_VICTORIA);   //si ganó PUSH de VICTORIA 
    else if (vida_monse <= 0) meter_estado_en_pila(&pila_estados, ESTADO_DERROTA); // si perdió PUSH de DERROTA 
}

// Solo se actualiza el estado de ARRIBA de la pila 
void actualizar_estado_actual(void)
{
    int estado = ver_estado_actual(&pila_estados);       //la cima de la pila
    if (estado == ESTADO_MENU) actualizar_menu();
    if (estado == ESTADO_CINEMATICA) actualizar_estado_cinematica();
    if (estado == ESTADO_JUEGO) actualizar_juego();
    if (estado == ESTADO_PAUSA)
    {
        if (IsKeyPressed(KEY_P)) sacar_estado_de_pila(&pila_estados);   // regresa a lo de abajo el juego o cinemática) 
        if (IsKeyPressed(KEY_ESCAPE)) regresar_al_menu();
    }
    if (estado == ESTADO_VICTORIA && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE))) regresar_al_menu();
    if (estado == ESTADO_DERROTA)
    {
        if (IsKeyPressed(KEY_ENTER)) { sacar_estado_de_pila(&pila_estados); reiniciar_nivel(); }   // DERROTA queda JUEGO y se reinicia 
        if (IsKeyPressed(KEY_ESCAPE)) regresar_al_menu();
    }
}

// el Menú con título rojo y 3 opciones , la elegida va en blanco con 
void dibujar_menu(void)
{
    const char *opciones[3] = { "Iniciar cinematica", "Jugar partida directa", "Salir" };
    ClearBackground((Color){ 10, 10, 15, 255 });   
    dibujar_texto_centrado("BILLY BILLY", 150, 90, (Color){ 200, 0, 0, 255 });
    for (int i = 0; i < 3; i++)
    {
        dibujar_texto_centrado(opciones[i], 350 + i * 60, 32, (i == opcion_menu) ? RAYWHITE : GRAY);   
        if (i == opcion_menu) DrawText(">", (ANCHO_VENTANA - MeasureText(opciones[i], 32)) / 2 - 40, 350 + i * 60, 32, RED);
    }
    dibujar_texto_centrado("Flechas para moverte  -  ENTER para elegir", 640, 20, DARKGRAY);
}

// Barra de vida se dibuja un rectángulo por cada punto de vida ponerla gris si ya se perdió 
void dibujar_barra_de_vida(int x, int y, int vida, int vida_maxima, Color color)
{
    for (int i = 0; i < vida_maxima; i++)
    {
        DrawRectangle(x + i * 44, y, 40, 16, (i < vida) ? color : DARKGRAY);   //relleno
        DrawRectangleLines(x + i * 44, y, 40, 16, BLACK);                      //orilla
    }
}

// Dibuja el juego,  primero todo lo 3D y después el HUD en 2D 
void dibujar_juego(void)
{
    ClearBackground((Color){ 12, 14, 20, 255 });  // fondo gris azulado muy oscuro 
    BeginMode3D(camara);                       
    actualizar_luces(camara.position, 1);      //1 = TV encendida) 
    dibujar_escenario();                       // pasillo, plataformas, picos, monedas, mesa y TV 
    dibujar_sierras();
    dibujar_monse();
    if (vida_villano > 0) dibujar_villano(villano.posicion, ESCALA_VILLANO);
    dibujar_pantalla_tv(1);                    // la pantalla brilla sola 
    dibujar_haces_de_luz();                    // lo transparente va al final 
    EndMode3D();                               // todo es 2D (como glOrtho)
    DrawRectangle(10, 10, 250, 82, (Color){ 0, 0, 0, 140 });    //fondo negro semitransparente 
    DrawText("MONSE", 20, 16, 20, PINK);
    dibujar_barra_de_vida(20, 40, vida_monse, VIDAS_MONSE, RED);
    DrawText(TextFormat("MONEDAS: %d / %d", monedas_recogidas, NUM_MONEDAS), 20, 66, 20, GOLD);   
    if (villano.pelea_activa)                  // la barra de Billy solo aparece en el cuarto final
    {
        DrawRectangle(ANCHO_VENTANA - 270, 10, 250, 56, (Color){ 0, 0, 0, 140 });
        DrawText("BILLY", ANCHO_VENTANA - 260, 16, 20, RED);
        dibujar_barra_de_vida(ANCHO_VENTANA - 260, 40, vida_villano, VIDAS_VILLANO, PURPLE);
    }
    DrawText("A/D mover   ESPACIO saltar   J golpear   P pausa   O camara   ESC menu", 20, ALTO_VENTANA - 28, 18, LIGHTGRAY);   
}

// Dibuja el estado que le toca cuando esta en PAUSA dibuja primero el de abajo de la pila 
void dibujar_estado(int estado)
{
    if (estado == ESTADO_MENU) dibujar_menu();
    if (estado == ESTADO_CINEMATICA) dibujar_cinematica();
    if (estado == ESTADO_JUEGO) dibujar_juego();
    if (estado == ESTADO_PAUSA)
    {
        dibujar_estado(pila_estados.datos[pila_estados.tope - 2]);   // el estado justo debajo de la cima 
        DrawRectangle(0, 0, ANCHO_VENTANA, ALTO_VENTANA, (Color){ 0, 0, 0, 170 });   // oscurece la pantalla 
        dibujar_texto_centrado("PAUSA", 300, 80, RAYWHITE);
        dibujar_texto_centrado("P para continuar   -   ESC para ir al menu", 400, 24, LIGHTGRAY);
    }
    if (estado == ESTADO_VICTORIA)
    {
        ClearBackground(BLACK);
        dibujar_texto_centrado("ESCAPASTE!", 220, 90, GOLD);
        dibujar_texto_centrado(TextFormat("Monedas recogidas: %d / %d", monedas_recogidas, NUM_MONEDAS), 360, 32, RAYWHITE);
        dibujar_texto_centrado("ENTER para regresar al menu", 460, 24, LIGHTGRAY);
    }
    if (estado == ESTADO_DERROTA)
    {
        ClearBackground(BLACK);
        dibujar_texto_centrado("GAME OVER", 260, 90, RED);
        dibujar_texto_centrado("ENTER para reintentar   -   ESC para ir al menu", 420, 24, LIGHTGRAY);
    }
}

int main(void)
{
    SetTraceLogLevel(LOG_NONE);                          
    InitWindow(ANCHO_VENTANA, ALTO_VENTANA, TITULO_VENTANA);   
    SetExitKey(KEY_NULL);                                // ESC se usa para ir al menu 
    SetTargetFPS(FPS_JUEGO);                            
    ChangeDirectory(TextFormat("%s..", GetApplicationDirectory()));   
    cargar_escenario();                                  // texturas, plataformas, picos y monedas 
    cargar_monse();                                      // textura del top 
    cargar_villano();                                    // grafo, textura y malla de la cara 
    cargar_cinematica();                                 // árbol de diálogo 
    meter_estado_en_pila(&pila_estados, ESTADO_MENU);    // el MENU siempre está al fondo de la pila 
    while (!WindowShouldClose() && !quiere_salir)        
    {
        actualizar_estado_actual();                      //teclas 
        BeginDrawing();                                 
        dibujar_estado(ver_estado_actual(&pila_estados));
        EndDrawing();                                    
    }
    liberar_cinematica();                               
    liberar_villano();                                   
    liberar_monse();                                     
    liberar_escenario();                                 
    CloseWindow();                                       
    return 0;
}
