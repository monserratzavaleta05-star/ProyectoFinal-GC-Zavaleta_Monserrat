/*
  Monse.c resolucion de los prototipos sobre el persoonaje principal, se crea todo
  su ropa la textura el cuerpo entero, vidas que tengo 
 */
#include <math.h>             
#include "raylib.h"
#include "rlgl.h"             
#include "ajustes_juego.h"
#include "monse.h"
#include "escenario.h"        // plataformas, picos, monedas y luces 
#include "villano.h"          // para golpear a Billy 

Monse monse;                       
int vida_monse = VIDAS_MONSE;      //  vidas que me quedan 
int monedas_recogidas = 0;         
Texture2D textura_top;             //textura del top

// Crea la textura del top
void cargar_monse(void)
{
    Image imagen = GenImageColor(64, 64, COLOR_TOP_MONSE);   
    for (int y = 0; y < 64; y += 10)                         
    {
        ImageDrawRectangle(&imagen, 0, y, 64, 3, (Color){ 255, 190, 220, 255 });   //las rayas que sean de 3 pixeles
    }
    ExportImage(imagen, "assets/textura_monse_top.png");    
    textura_top = LoadTextureFromImage(imagen);             
    UnloadImage(imagen);                                    
    reiniciar_monse(2.0f);
}

// Libera la textura 
void liberar_monse(void)
{
    UnloadTexture(textura_top);
}

//mantener a monse de pie, todo queda en 0, mira hacia la derecha , tiene los pies en el piso , el angulo del
//cuerpo sera de lado un poco hacia la camara
void reiniciar_monse(float x)
{
    monse = (Monse){ 0 };                          
    monse.posicion = (Vector3){ x, 0.0f, 0.0f };   
    monse.direccion = 1;                           
    monse.angulo_cuerpo = 60.0f;                   
    monse.en_piso = 1;
}

//el cuerpo empieza 0.01 arriba de los pies 
BoundingBox obtener_caja_monse(void)
{
    Vector3 p = monse.posicion;
    return (BoundingBox){ { p.x - 0.35f, p.y + 0.01f, -0.3f },          
                          { p.x + 0.35f, p.y + ALTURA_MONSE, 0.3f } }; 
}

// movimiento del brazo, hacia donde mira 
BoundingBox obtener_caja_golpe(void)
{
    float x1 = monse.posicion.x + monse.direccion * 0.35f;   // donde termina mi cuerpo 
    float x2 = x1 + monse.direccion * DISTANCIA_GOLPE;       // hasta donde llega el puño 
    float y = monse.posicion.y;
    return (BoundingBox){ { fminf(x1, x2), y + 0.5f, -0.5f }, { fmaxf(x1, x2), y + 1.6f, 0.5f } };   
}

// Determinar si choco con algo solido ya que declare que no puedo traspasar al villano
 //limite del mapa plataformas y no traspasar las cajas 
int revisar_choque_con_paredes(void)
{
    BoundingBox caja = obtener_caja_monse();
    for (int i = 0; i < NUM_PLATAFORMAS; i++)
    {
        if (CheckCollisionBoxes(caja, obtener_caja_plataforma(i))) return 1;   
    }
    if (CheckCollisionBoxes(caja, obtener_caja_limite_izquierdo())) return 1;   
    if (vida_villano > 0 && CheckCollisionBoxes(caja, obtener_caja_villano())) return 1;   // no se puede atravesar al villano 
    return 0;
}

// Teclas para mover al personaje principal, gravedad que tanto salta y cuando cae
// asi como cuando choco con algo
void mover_monse(float dt)
{
    float velocidad_x = 0.0f;                         // si no se aprieta nada no se movera 
    monse.corriendo = 0;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
     velocidad_x = VELOCIDAD_MONSE;  
     monse.direccion = 1;
       monse.corriendo = 1; 
       }   //que hará cuando toque una tecla
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  { 
        velocidad_x = -VELOCIDAD_MONSE; 
        monse.direccion = -1; monse.corriendo = 1; 
    }
    monse.angulo_cuerpo = 60.0f * monse.direccion;   //mueve el cuerpo hacia donde camina
    // Saltara solo si está en el piso y velocidad = raiz(2 * gravedad * altura) se usa esta formula fisica 
    if (IsKeyPressed(KEY_SPACE) && monse.en_piso)   
    {
        monse.velocidad_y = sqrtf(2.0f * GRAVEDAD * ALTURA_SALTO);   // velocidad hacia arriba 
        monse.en_piso = 0;
    }
    //declarar que con j se pega y cuanto tiempo entre golpe
    if (IsKeyPressed(KEY_J) && monse.espera_golpe <= 0.0f)
    {
        monse.tiempo_golpe = 0.25f;                   // tiempo del brazo que se mantienes al frente 1/4 de segundo 
        monse.espera_golpe = ESPERA_ENTRE_GOLPES;     // no puede volver a golpear hasta que pase este tiempo 
        if (villano.pelea_activa && vida_villano > 0 && CheckCollisionBoxes(obtener_caja_golpe(), obtener_caja_villano()))
        {
            golpear_villano();                        //si el puño toca al villano le baja una vida 
        }
    }
    //si choca, se regresa a donde estaba 
    float x_anterior = monse.posicion.x;
    monse.posicion.x += velocidad_x * dt;             
    if (revisar_choque_con_paredes()) monse.posicion.x = x_anterior;
    /* Mover en Y con gravedad */
    monse.velocidad_y -= GRAVEDAD * dt;               // la gravedad le quita velocidad hacia arriba cada cuadro 
    float y_anterior = monse.posicion.y;
    monse.posicion.y += monse.velocidad_y * dt;
    monse.en_piso = 0;                                // se vuelve a poner en 1 si toca algo abajo 
    if (monse.posicion.y <= 0.0f)                     // llegó al piso
    {
        monse.posicion.y = 0.0f;
        monse.velocidad_y = 0.0f;
        monse.en_piso = 1;
    }
    for (int i = 0; i < NUM_PLATAFORMAS; i++)        
    {
        BoundingBox caja = obtener_caja_plataforma(i);
        if (CheckCollisionBoxes(obtener_caja_monse(), caja))
        {
            if (monse.velocidad_y <= 0.0f) { monse.posicion.y = caja.max.y; monse.en_piso = 1; }   // venía cayendo
            else monse.posicion.y = y_anterior;                                                     // venía subiendo
            monse.velocidad_y = 0.0f;
        }
    }
}

/* Avanza los relojes de animación, parpadeo y golpe (los que bajan, se "acaban" al llegar a 0) */
void animar_monse(float dt)
{
    monse.tiempo_animacion += dt;     
    monse.tiempo_invencible -= dt;     
    monse.tiempo_golpe -= dt;          
    monse.espera_golpe -= dt;         
}

// Le quita 1 de vida si no está parpadeando y Regresa 1 si sí le hizo daño 
int recibir_dano_monse(void)
{
    if (monse.tiempo_invencible > 0.0f) return 0;      // es invencible
    vida_monse--;
    monse.tiempo_invencible = TIEMPO_INVENCIBLE;        // 1 segundo parpadeando 
    return 1;
}

// Si toca picos pierde 1 de vida y rebota hacia arriba 
void revisar_choque_con_picos(void)
{
    for (int i = 0; i < NUM_GRUPOS_PICOS; i++)
    {
        if (CheckCollisionBoxes(obtener_caja_monse(), obtener_caja_pico(i)) && recibir_dano_monse())
        {
            monse.velocidad_y = 7.0f;   // rebote para salir de los picos 
            monse.en_piso = 0;
        }
    }
}

// si toca una moneda la quita y suma 1 
void revisar_choque_con_monedas(void)
{
    Objeto *actual = lista_monedas;         // empieza en la primera moneda 
    while (actual != NULL)                  
    {
        Objeto *siguiente = actual->sig;    // se guarda antes
        if (CheckCollisionBoxes(obtener_caja_monse(), obtener_caja_moneda(actual)))
        {
            lista_monedas = quitar_de_lista(lista_monedas, actual);   // la saca de la lista y hace free 
            monedas_recogidas++;
        }
        actual = siguiente;                 // pasa a la siguiente moneda 
    }
}

// Brazo se traslada al hombro y gira "angulo" en X 
void dibujar_brazo(float x_hombro, float angulo)
{
    rlPushMatrix();                                 
    rlTranslatef(x_hombro, 0.17f, 0.0f);            
    rlRotatef(angulo, 1, 0, 0);                      // gira desde el hombro (eje X) 
    dibujar_cubo_con_luz((Vector3){ 0, -0.28f, 0 }, 0.13f, 0.56f, 0.13f, COLOR_PIEL_MONSE);   // el brazo cuelga hacia abajo 
    rlPopMatrix();                                   
}

// Pierna con tenis se traslada a la cadera y gira en X 
void dibujar_pierna(float x_cadera, float angulo)
{
    rlPushMatrix();
    rlTranslatef(x_cadera, -0.33f, 0.0f);            //a la cadera 
    rlRotatef(angulo, 1, 0, 0);                      // gira desde la cadera 
    Vector3 base = { 0, -0.68f, 0 };                 // la pierna va de la cadera hacia abajo 
    DrawCylinder(base, 0.075f, 0.08f, 0.68f, 8, calcular_color_con_luz(base, COLOR_PIEL_MONSE));  
    dibujar_cubo_con_luz((Vector3){ 0, -0.72f, 0.05f }, 0.17f, 0.14f, 0.28f, COLOR_TENIS_MONSE);   // tenis, un poco hacia el frente 
    rlPopMatrix();
}

//Dibuja a Monse completa con su árbol jerárquico 
void dibujar_monse(void)
{
    // Parpadeo mientras es invencible se salta algunos cuadros 
    if (monse.tiempo_invencible > 0.0f && ((int)(monse.tiempo_invencible * 10)) % 2 == 0) return;
    // Ángulos así el brazo va y viene 
    float t = monse.tiempo_animacion;
    float brazo = 0.0f, pierna = 0.0f;                         // brazos y piernas derechos 
    if (monse.corriendo && monse.en_piso)                      // al correr se balancean 
    {
        brazo = sinf(t * 10.0f) * 35.0f;                       // hasta 35 grados para adelante y atrás 
        pierna = sinf(t * 10.0f) * 30.0f;
    }
    if (!monse.en_piso) pierna = 20.0f;                        // al saltar dobla las piernas 
    float brazo_derecho = -brazo;                              // el brazo derecho va al revés que el izquierdo 
    if (monse.tiempo_golpe > 0.0f) brazo_derecho = -90.0f;     //golpe del brazo derecho al frente 
    aplicar_material(material_monse);                          
    rlPushMatrix();                                           
    rlTranslatef(monse.posicion.x, monse.posicion.y, monse.posicion.z);
    rlRotatef(monse.angulo_cuerpo, 0, 1, 0);                   // gira todo el cuerpo hacia donde camina 
        rlPushMatrix();                                        // TORSO 
        rlTranslatef(0.0f, 1.15f, 0.0f);                       
        rlSetTexture(textura_top.id);                          // el top lleva rayitas 
        dibujar_cubo_con_luz((Vector3){ 0, 0, 0 }, 0.5f, 0.42f, 0.28f, WHITE);
        rlSetTexture(0);                                       // quitar la textura para lo demás 
            rlPushMatrix();                                    
            rlTranslatef(0.0f, 0.40f, 0.0f);                  
            rlRotatef(monse.giro_cabeza, 0, 1, 0);             // voltear a los lados 
            Vector3 centro = { 0, 0, 0 };
            DrawSphere(centro, 0.22f, calcular_color_con_luz(centro, COLOR_PIEL_MONSE));   // cabeza 
            DrawSphere((Vector3){ -0.08f, 0.03f, 0.19f }, 0.035f, BLACK);                   // ojo izquierdo 
            DrawSphere((Vector3){  0.08f, 0.03f, 0.19f }, 0.035f, BLACK);                   // ojo derecho 
            dibujar_cubo_con_luz((Vector3){ 0, -0.09f, 0.2f }, 0.10f, 0.025f, 0.03f, (Color){ 190, 40, 100, 255 });   // boca rosa oscuro 
            DrawSphere((Vector3){ 0, 0.08f, -0.06f }, 0.23f, calcular_color_con_luz(centro, COLOR_CABELLO_MONSE));    // cabello de arriba 
            dibujar_cubo_con_luz((Vector3){ 0, -0.12f, -0.15f }, 0.42f, 0.42f, 0.12f, COLOR_CABELLO_MONSE);          // cabello largo atrás 
            rlPopMatrix();                                     // regresa al torso 
        dibujar_brazo(-0.32f, brazo);                         
        dibujar_brazo(0.32f, brazo_derecho);                   
        dibujar_cubo_con_luz((Vector3){ 0, -0.30f, 0 }, 0.48f, 0.22f, 0.27f, COLOR_SHORT_MONSE);   // short azul 
        dibujar_pierna(-0.12f, -pierna);                       
        dibujar_pierna(0.12f, pierna);
        rlPopMatrix();                                         
    rlPopMatrix();                                             
}
