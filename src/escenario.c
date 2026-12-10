/* en este archivo se hablara acerca del escenario donde esta presente el pasllo prinicpal
 donde la pared es de azulejos y piso, plataformas, picos, monedas,
 mesa y TV, texturas, 2 luces y 3 materiales.
 */
#include <math.h>        
#include "raylib.h"
#include "raymath.h"     //operaciones con vectores
#include "rlgl.h"        
#include "escenario.h"

Plataforma plataformas[NUM_PLATAFORMAS];   //cajas cafe
Vector3 picos[NUM_GRUPOS_PICOS];           
Objeto *lista_monedas = NULL;             

// Los 3 tipos de materiales 
MaterialSimple material_villano   = { 0.9f,   0.8f,   0.30f,    16.0f };   
MaterialSimple material_monse     = { 1.0f,   0.9f,   0.50f,    32.0f };   
MaterialSimple material_escenario = { 0.8f,   0.8f,   0.05f,     4.0f };   
MaterialSimple material_actual;            // el que se esta usando en este momento 

// Las luces que se utilizaran
Vector3 direccion_luz_global, color_luz_global;   //direccional ,hacia dónde apunta y su color
Vector3 posicion_luz_tv, color_luz_tv;            //puntual dónde está y su color
Vector3 posicion_ojo;                             // la cámara y es para el brillo especular

Texture2D textura_azulejos;                
Texture2D textura_piso; 

//uso de luces dentro del juego 
void actualizar_luces(Vector3 posicion_camara, int tv_encendida)
{
    direccion_luz_global = Vector3Normalize((Vector3){ 0.3f, -1.0f, -0.5f });   //viene  de arriba
    color_luz_global = Vector3Scale((Vector3){ 0.55f, 0.65f, 0.90f }, INTENSIDAD_LUZ_GLOBAL);   
    posicion_luz_tv = (Vector3){ POSICION_TV_X - 1.0f, 5.5f, 4.0f };    // arriba y enfrente del villano 
    float intensidad = INTENSIDAD_LUZ_TV;
    if (GetRandomValue(0, 100) < 10) intensidad = intensidad * 0.25f;   // 10% de los cuadros baja la luz y parpadea
    if (!tv_encendida) intensidad = 0.0f;                               // TV apagada por lo tanto sin luz 2 
    color_luz_tv = Vector3Scale((Vector3){ 1.0f, 0.95f, 0.75f }, intensidad);  
   posicion_ojo = posicion_camara;
}

// material del cual se dibujara después */
void aplicar_material(MaterialSimple material)
{
    material_actual = material;
}

// como carcular la luz = color * (ambiental + difusa luz 1 + difusa luz 2) + especular 
Color calcular_luz(Vector3 punto, Vector3 normal, Color color)
{
    MaterialSimple m = material_actual;
    //luz ambiental 
    Vector3 luz = Vector3Scale(color_luz_global, INTENSIDAD_AMBIENTAL * m.ambiental);
    //producto punto entre la normal y la dirección hacia la luz 
    float difusa1 = fmaxf(Vector3DotProduct(normal, Vector3Negate(direccion_luz_global)), 0.0f);   
    luz = Vector3Add(luz, Vector3Scale(color_luz_global, difusa1 * m.difuso));
    //luz que se va apagando con la distancia
    Vector3 hacia_luz2 = Vector3Subtract(posicion_luz_tv, punto);       
    float distancia = Vector3Length(hacia_luz2);
    hacia_luz2 = Vector3Normalize(hacia_luz2);                         
    float atenuacion = 1.0f / (1.0f + 0.02f * distancia * distancia);   //entre mas lejos menos luz
    float difusa2 = fmaxf(Vector3DotProduct(normal, hacia_luz2), 0.0f) * atenuacion;
    luz = Vector3Add(luz, Vector3Scale(color_luz_tv, difusa2 * m.difuso));
    // Luz especular entre la luz y el ojo*/
    Vector3 medio = Vector3Normalize(Vector3Add(hacia_luz2, Vector3Normalize(Vector3Subtract(posicion_ojo, punto))));
    float especular = powf(fmaxf(Vector3DotProduct(normal, medio), 0.0f), m.brillo) * atenuacion * m.especular;   // brillo alto = brillito más chico
    float r = color.r * luz.x + 255.0f * especular * color_luz_tv.x;    // color del objeto * luz + brillito 
    float g = color.g * luz.y + 255.0f * especular * color_luz_tv.y;
    float b = color.b * luz.z + 255.0f * especular * color_luz_tv.z;
    return (Color){ (unsigned char)fminf(r, 255), (unsigned char)fminf(g, 255), (unsigned char)fminf(b, 255), color.a };   
}

// Un vértice con luz.Si estamos dentro de rlPushMatrix, primero se pasa el punto y la normal al mundo 
void poner_vertice_con_luz(Vector3 punto, Vector3 normal, Color color, float u, float v)
{
    Matrix matriz = rlGetMatrixTransform();                     
    Vector3 punto_mundo = Vector3Transform(punto, matriz);      // dónde queda el punto en el mundo 
    Vector3 normal_mundo = Vector3Normalize(Vector3Subtract(Vector3Transform(Vector3Add(punto, normal), matriz), punto_mundo));   
    Color c = calcular_luz(punto_mundo, normal_mundo, color);
    rlColor4ub(c.r, c.g, c.b, c.a);          
    rlTexCoord2f(u, v);                      
    rlVertex3f(punto.x, punto.y, punto.z);   
}

void dibujar_cara_con_luz(Vector3 centro, Vector3 a, Vector3 b, Vector3 c, Vector3 d, Vector3 normal, Color color)
{
    poner_vertice_con_luz(Vector3Add(centro, a), normal, color, 0, 1);   
    poner_vertice_con_luz(Vector3Add(centro, b), normal, color, 1, 1);  
    poner_vertice_con_luz(Vector3Add(centro, c), normal, color, 1, 0);  
    poner_vertice_con_luz(Vector3Add(centro, d), normal, color, 0, 0);  
}

void dibujar_cubo_con_luz(Vector3 centro, float ancho, float alto, float fondo, Color color)
{
    float x = ancho / 2, y = alto / 2, z = fondo / 2;   
    rlBegin(RL_QUADS);  
    dibujar_cara_con_luz(centro, (Vector3){ -x, -y,  z }, (Vector3){  x, -y,  z }, (Vector3){  x,  y,  z }, (Vector3){ -x,  y,  z }, (Vector3){ 0, 0,  1 }, color);  
    dibujar_cara_con_luz(centro, (Vector3){  x, -y, -z }, (Vector3){ -x, -y, -z }, (Vector3){ -x,  y, -z }, (Vector3){  x,  y, -z }, (Vector3){ 0, 0, -1 }, color);  
    dibujar_cara_con_luz(centro, (Vector3){  x, -y,  z }, (Vector3){  x, -y, -z }, (Vector3){  x,  y, -z }, (Vector3){  x,  y,  z }, (Vector3){ 1, 0,  0 }, color);  
    dibujar_cara_con_luz(centro, (Vector3){ -x, -y, -z }, (Vector3){ -x, -y,  z }, (Vector3){ -x,  y,  z }, (Vector3){ -x,  y, -z }, (Vector3){-1, 0,  0 }, color);  
    dibujar_cara_con_luz(centro, (Vector3){ -x,  y,  z }, (Vector3){  x,  y,  z }, (Vector3){  x,  y, -z }, (Vector3){ -x,  y, -z }, (Vector3){ 0, 1,  0 }, color);  
    dibujar_cara_con_luz(centro, (Vector3){ -x, -y, -z }, (Vector3){  x, -y, -z }, (Vector3){  x, -y,  z }, (Vector3){ -x, -y,  z }, (Vector3){ 0,-1,  0 }, color);  
    rlEnd();             
}

// Un solo color con luz para esferas y cilindros 
Color calcular_color_con_luz(Vector3 punto, Color color)
{
    return calcular_luz(Vector3Transform(punto, rlGetMatrixTransform()), (Vector3){ 0, 0, 1 }, color);
}

// Azulejos blancos con manchas de sangre
Texture2D crear_textura_azulejos(void)
{
    Image imagen = GenImageColor(256, 256, (Color){ 205, 205, 198, 255 });   
    for (int i = 0; i < 256; i += 32)      
    {
        ImageDrawRectangle(&imagen, i, 0, 3, 256, (Color){ 85, 85, 80, 255 });   //linea vertical
        ImageDrawRectangle(&imagen, 0, i, 256, 3, (Color){ 85, 85, 80, 255 });   //línea horizontal 
    }
    for (int i = 0; i < 5; i++)            // 5 manchas de sangre seca o sea círculo en lugar y tamaño al azar 
    {
        ImageDrawCircle(&imagen, GetRandomValue(10, 245), GetRandomValue(10, 245), GetRandomValue(4, 9), (Color){ 85, 5, 5, 255 });
    }
    ExportImage(imagen, "assets/textura_azulejos.png");    
    Texture2D textura = LoadTextureFromImage(imagen);       
    UnloadImage(imagen);                                    
    return textura;
}

// Piso de concreto en losas ,cuadros de dos grises 
Texture2D crear_textura_piso(void)
{
    Image imagen = GenImageChecked(256, 256, 64, 64, (Color){ 100, 103, 110, 255 }, (Color){ 88, 91, 98, 255 });   
    ExportImage(imagen, "assets/textura_piso.png");
    Texture2D textura = LoadTextureFromImage(imagen);
    UnloadImage(imagen);
    return textura;
}
// Crea las texturas y acomoda plataformas, picos y monedas 
void cargar_escenario(void)
{
    SetRandomSeed(7);   // las manchas salen siempre en el mismo lugar 
    textura_azulejos = crear_textura_azulejos();
    textura_piso = crear_textura_piso();
    
    plataformas[0] = (Plataforma){ { 21.0f, 0.5f, 0 }, { 3.0f, 1.0f, 2.0f } };
    plataformas[1] = (Plataforma){ { 34.0f, 0.6f, 0 }, { 3.0f, 1.2f, 2.0f } };
    plataformas[2] = (Plataforma){ { 48.0f, 0.5f, 0 }, { 3.0f, 1.0f, 2.0f } };
    plataformas[3] = (Plataforma){ { 61.0f, 0.6f, 0 }, { 3.0f, 1.2f, 2.0f } };
    // Picos repartidos igual a lo largo del pasillo, el primero en x = 14 y luego cada cierta distancia 
    for (int i = 0; i < NUM_GRUPOS_PICOS; i++)
    {
        picos[i] = (Vector3){ 14.0f + i * (INICIO_CUARTO_VILLANO - 14.0f) / NUM_GRUPOS_PICOS, 0.0f, 0.0f };
    }
    crear_monedas();
    actualizar_luces((Vector3){ 0, 3, 14 }, 1);   // valores iniciales de las luces
}

// Libera la lista de monedas  y las texturas 
void liberar_escenario(void)
{
    lista_monedas = borrar_lista(lista_monedas);
    UnloadTexture(textura_azulejos);
    UnloadTexture(textura_piso);
}

// Crea las monedas repartidas por el pasillo, todas a la misma altura, y las mete a la LISTA 
void crear_monedas(void)
{
    lista_monedas = borrar_lista(lista_monedas);                        // por si quedaban de antes 
    float separacion = (INICIO_CUARTO_VILLANO - 12.0f) / NUM_MONEDAS;   // distancia entre moneda y moneda 
    for (int i = 0; i < NUM_MONEDAS; i++)
    {
        lista_monedas = agregar_a_lista(lista_monedas, (Vector3){ 8.0f + i * separacion, ALTURA_MONEDAS, 0.0f });   // malloc de cada moneda 
    }
}

// Caja de la plataforma 
BoundingBox obtener_caja_plataforma(int i)
{
    Vector3 c = plataformas[i].posicion;
    Vector3 t = Vector3Scale(plataformas[i].tamano, 0.5f);   
    return (BoundingBox){ Vector3Subtract(c, t), Vector3Add(c, t) };
}

// Caja de un grupo de picos 
BoundingBox obtener_caja_pico(int i)
{
    float medio_ancho = CONOS_POR_GRUPO * 0.25f - 0.1f;      // cada cono mide 0.5 de ancho 
    return (BoundingBox){ { picos[i].x - medio_ancho, 0.0f, -0.3f }, { picos[i].x + medio_ancho, ALTURA_PICOS * 0.7f, 0.3f } };
}

// Caja de una moneda: 
BoundingBox obtener_caja_moneda(Objeto *moneda)
{
    Vector3 c = moneda->posicion;
    return (BoundingBox){ { c.x - 0.3f, c.y - 0.3f, -0.3f }, { c.x + 0.3f, c.y + 0.3f, 0.3f } };
}

//límite del mapa yo no puede pasar de x = 0 hacia la izquierda 
BoundingBox obtener_caja_limite_izquierdo(void)
{
    return (BoundingBox){ { -3.0f, 0.0f, -3.0f }, { 0.0f, 20.0f, 3.0f } };
}

// Pared y piso hechos de cuadritos de 1x1, cada esquina con su luz 
void dibujar_pasillo(void)
{
    rlSetTexture(textura_azulejos.id);   
    rlBegin(RL_QUADS);
    for (float x = -12.0f; x < LARGO_PASILLO + 4.0f; x += 1.0f)      // a lo largo del pasillo 
    {
        for (float y = 0.0f; y < ALTO_PARED; y += 1.0f)               // hacia arriba y pared del fondo 
        {
            Vector3 n = { 0, 0, 1 };                                  // normal de la pared que esta hacia la cámara 
            poner_vertice_con_luz((Vector3){ x, y, Z_PARED }, n, WHITE, x / 8, y / 8);   // la textura tiene 8 azulejos 
            poner_vertice_con_luz((Vector3){ x + 1, y, Z_PARED }, n, WHITE, (x + 1) / 8, y / 8);
            poner_vertice_con_luz((Vector3){ x + 1, y + 1, Z_PARED }, n, WHITE, (x + 1) / 8, (y + 1) / 8);
            poner_vertice_con_luz((Vector3){ x, y + 1, Z_PARED }, n, WHITE, x / 8, (y + 1) / 8);
        }
    }
    rlEnd();
    rlSetTexture(textura_piso.id);
    rlBegin(RL_QUADS);
    for (float x = -12.0f; x < LARGO_PASILLO + 4.0f; x += 1.0f)
    {
        for (float z = Z_PARED; z < Z_PARED + 16.0f; z += 1.0f)      // de la pared hasta la cámara y el piso 
        {
            Vector3 n = { 0, 1, 0 };                                  // normal del piso, hacia arriba 
            poner_vertice_con_luz((Vector3){ x, 0, z }, n, WHITE, x / 8, z / 8);
            poner_vertice_con_luz((Vector3){ x, 0, z + 1 }, n, WHITE, x / 8, (z + 1) / 8);
            poner_vertice_con_luz((Vector3){ x + 1, 0, z + 1 }, n, WHITE, (x + 1) / 8, (z + 1) / 8);
            poner_vertice_con_luz((Vector3){ x + 1, 0, z }, n, WHITE, (x + 1) / 8, z / 8);
        }
    }
    rlEnd();
    rlSetTexture(0);                    
}

// pasillo, plataformas, picos, monedas, mesa y TV 
void dibujar_escenario(void)
{
    aplicar_material(material_escenario);
    dibujar_pasillo();
    //cajas cafe sin texrura
    for (int i = 0; i < NUM_PLATAFORMAS; i++)
    {
        Vector3 t = plataformas[i].tamano;
        dibujar_cubo_con_luz(plataformas[i].posicion, t.x, t.y, t.z, COLOR_PLATAFORMAS);
        DrawCubeWires(plataformas[i].posicion, t.x, t.y, t.z, (Color){ 70, 40, 20, 255 });   // orilla oscura 
    }
    //conos rojo o sea los picos
    for (int i = 0; i < NUM_GRUPOS_PICOS; i++)
    {
        for (int k = 0; k < CONOS_POR_GRUPO; k++)                            // los conos por grupo, uno junto al otro 
        {
            float x = picos[i].x - (CONOS_POR_GRUPO - 1) * 0.25f + k * 0.5f;   // centrados en el grupo, cada 0.5 
            DrawCylinder((Vector3){ x, 0.0f, 0.0f }, 0.0f, 0.2f, ALTURA_PICOS, 8, COLOR_PICOS);   //rojo brillante 
        }
    }
    // como estan las monedas , frente a la camara y quietas , recorrera la lista de las monedas
    for (Objeto *m = lista_monedas; m != NULL; m = m->sig)                   
    {
        Vector3 p = m->posicion;
        DrawCylinderEx((Vector3){ p.x, p.y, -0.05f }, (Vector3){ p.x, p.y, 0.05f }, 0.3f, 0.3f, 16, calcular_color_con_luz(p, GOLD));   
    }
    // crea la Mesa de metal y una TV con una caja
    float x = POSICION_TV_X, z = -1.5f;
    Color metal = { 100, 60, 40, 255 };
    dibujar_cubo_con_luz((Vector3){ x, 1.15f, z }, 3.0f, 0.1f, 1.8f, metal);   
    for (int i = -1; i <= 1; i += 2)                                           
    {
        dibujar_cubo_con_luz((Vector3){ x + i * 1.4f, 0.55f, z - 0.8f }, 0.1f, 1.1f, 0.1f, metal);   //dibuja la pata de enfrente
        dibujar_cubo_con_luz((Vector3){ x + i * 1.4f, 0.55f, z + 0.8f }, 0.1f, 1.1f, 0.1f, metal);   //dibuja la pata de enfrente
    }
    dibujar_cubo_con_luz((Vector3){ x, 2.2f, z }, 2.6f, 2.0f, 1.7f, (Color){ 45, 42, 38, 255 });    //dibuja la caja de la tv
}

// Pantalla de la TV: sin luz porque ella misma brilla y si esta encendida tiene estática 
void dibujar_pantalla_tv(int tv_encendida)
{
    Color color = { 15, 20, 18, 255 };                                 //si esta apagada casi negra
    if (tv_encendida)
    {
        unsigned char brillo = (unsigned char)GetRandomValue(150, 200);   // cada cuadro cambia un poco que es la estática 
        color = (Color){ brillo - 30, brillo - 10, brillo, 255 };      
    }
    DrawCube((Vector3){ POSICION_TV_X, 2.2f, -0.64f }, 2.1f, 1.5f, 0.04f, color);   // un cubo muy delgado al frente de la TV 
}

// cubos blancos semitransparentes 
void dibujar_haces_de_luz(void)
{
    float posiciones[4] = { LARGO_PASILLO * 0.12f, LARGO_PASILLO * 0.38f, LARGO_PASILLO * 0.62f, POSICION_TV_X - 3.0f };  
    rlDrawRenderBatchActive();   //dibuja lo pendiente antes de cambiar el modo 
    rlDisableDepthMask();        // que lo transparente no tapa lo de atrás 
    for (int i = 0; i < 4; i++)
    {
        rlPushMatrix();
        rlTranslatef(posiciones[i], 4.5f, -0.8f);
        rlRotatef(-18.0f, 0, 0, 1);                    // inclinado, haciendose ver como si entrara por una ventana 
        DrawCube((Vector3){ 0, 0, 0 }, 1.8f, 11.0f, 1.5f, (Color){ 220, 230, 255, 20 });   
        rlPopMatrix();
    }
    rlDrawRenderBatchActive();
    rlEnableDepthMask();         
}
