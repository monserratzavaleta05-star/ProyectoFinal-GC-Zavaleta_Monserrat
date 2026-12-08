#include "villano.h"
#include "rlgl.h"
#include <stdlib.h>
#include <math.h>

#define TOTAL_NODOS 69
#define TOTAL_ARISTAS 185
#define TEX_SIZE 128

#define NO_MOVIMIENTO 0
#define MOVIMIENTO_CEJA_IZQUIERDA 1
#define MOVIMIENTO_CEJA_DERECHA  2
#define MOVIMIENTO_BOCA 3
#define MOVIMIENTO_BOCA_IZQUIERDA 4
#define MOVIMIENTO_BOCA_DERECHA 5

typedef struct NodoVecino {
    int destino;
    struct NodoVecino *sig;
} NodoVecino;

typedef struct {
    float x, y, z;
    float h, v;
    NodoVecino *adyacente;
} Vertice;

typedef struct {
    float x_base, y_base, z_base;
    const char *nombre;
    int grupo;
} DatosPunto;

static Vertice grafo[TOTAL_NODOS];
static Texture2D tex_villano;
static int expresion_actual = 0;
static int frames_golpe = 0;

static const DatosPunto vertices_base[TOTAL_NODOS] = {
    { -0.1117f,  0.2011f,  0.08f, "Narizizqarriba",        NO_MOVIMIENTO },
    {  0.2305f, -0.1211f,  0.08f, "Narizder",              NO_MOVIMIENTO },
    {  0.1936f, -0.1874f,  0.08f, "Narizabajoder",         NO_MOVIMIENTO },
    { -0.3671f,  0.8686f,  0.00f, "FrenteIzq",             NO_MOVIMIENTO },
    { -0.0653f,  0.2306f,  0.02f, "Cejaenmedio",           NO_MOVIMIENTO },
    { -0.2027f, -0.1344f,  0.08f, "Narizizq",              NO_MOVIMIENTO },
    { -0.6229f,  0.6742f, -0.03f, "Cararribaizq",          NO_MOVIMIENTO },
    {  0.3413f,  0.2688f,  0.02f, "Cejabajoder",           NO_MOVIMIENTO },
    { -0.1661f, -0.2149f,  0.08f, "Narizizqfuera",         NO_MOVIMIENTO },
    { -0.5736f,  0.3989f, -0.03f, "Cararribaizq2",         NO_MOVIMIENTO },
    { -0.1368f, -0.1885f,  0.03f, "Carizizqabajo",         NO_MOVIMIENTO },
    { -0.3619f,  0.4760f,  0.02f, "Cejaizqarriba",         MOVIMIENTO_CEJA_IZQUIERDA },
    {  0.2331f,  0.1744f,  0.02f, "Ojoderabajo",           NO_MOVIMIENTO },
    { -0.0727f, -0.1842f,  0.08f, "Narizabajoizq",         NO_MOVIMIENTO },
    { -0.7632f,  0.1756f, -0.06f, "Cacheteizq",            NO_MOVIMIENTO },
    {  0.1524f,  0.1999f,  0.02f, "Ojocentroder",          NO_MOVIMIENTO },
    { -0.0602f, -0.0948f,  0.08f, "Narizizqarriba2",       NO_MOVIMIENTO },
    { -0.5610f, -0.0905f, -0.03f, "Pomuloizq",             NO_MOVIMIENTO },
    {  0.3196f,  0.3456f,  0.02f, "Cejaderenmedio",        MOVIMIENTO_CEJA_DERECHA },
    {  0.0223f, -0.1220f,  0.08f, "Narizabajopunta",       NO_MOVIMIENTO },
    { -0.4282f,  0.0510f, -0.04f, "Cacheteizq2",           MOVIMIENTO_BOCA_IZQUIERDA },
    {  0.4385f,  0.4868f,  0.02f, "Cejaderarriba",         MOVIMIENTO_CEJA_DERECHA },
    {  0.0314f, -0.2294f,  0.08f, "Narizpunta",            NO_MOVIMIENTO },
    { -0.5165f,  0.2068f, -0.02f, "Ojoizqesquina",         MOVIMIENTO_BOCA_IZQUIERDA },
    {  0.6233f,  0.4297f, -0.03f, "Cabezaizqsuperior",     NO_MOVIMIENTO },
    { -0.0703f, -0.3569f,  0.02f, "Labioizqarriba",        MOVIMIENTO_BOCA },
    { -0.4384f,  0.3241f,  0.00f, "Cejaesquinaizq",        MOVIMIENTO_CEJA_IZQUIERDA },
    {  0.4751f,  0.3318f,  0.00f, "Cejaesquinader",        MOVIMIENTO_CEJA_DERECHA },
    {  0.0314f, -0.3828f,  0.02f, "Bocacentroarriba",      MOVIMIENTO_BOCA },
    {  0.5538f,  0.2177f, -0.02f, "Ojoderafuera",          MOVIMIENTO_BOCA_DERECHA },
    {  0.0337f, -0.4296f,  0.02f, "Bocaenmedio",           MOVIMIENTO_BOCA },
    { -0.3664f,  0.2636f,  0.00f, "Cejabajoizq",           NO_MOVIMIENTO },
    {  0.4960f,  0.1854f, -0.02f, "Ojoderabajo2",          NO_MOVIMIENTO },
    {  0.0272f, -0.4944f,  0.02f, "Labiocenabajo",         MOVIMIENTO_BOCA },
    { -0.4451f,  0.1784f, -0.02f, "Ojoizqabajo",           NO_MOVIMIENTO },
    {  0.3678f,  0.1485f,  0.00f, "Ojoderabajo3",          NO_MOVIMIENTO },
    {  0.1235f, -0.3509f,  0.02f, "Bocaderarriba",         MOVIMIENTO_BOCA },
    { -0.3206f,  0.1516f,  0.00f, "Ojoizqabajo2",          NO_MOVIMIENTO },
    {  0.3983f,  0.2688f,  0.00f, "Cejaderabajo",          NO_MOVIMIENTO },
    { -0.3361f, -0.4725f,  0.00f, "Bocapuntaizq",          MOVIMIENTO_BOCA },
    { -0.2400f,  0.1695f,  0.02f, "Ojoabajoizq",           NO_MOVIMIENTO },
    {  0.7632f,  0.1887f, -0.06f, "cacheteder2",           NO_MOVIMIENTO },
    {  0.7361f, -0.1884f, -0.04f, "Caraesquinader",        NO_MOVIMIENTO },
    { -0.2790f,  0.2676f,  0.00f, "Cejaabajoizq",          NO_MOVIMIENTO },
    {  0.6356f,  0.6905f, -0.03f, "Carasuperiorder",       NO_MOVIMIENTO },
    { -0.6981f, -0.2630f, -0.04f, "Caraizqenmedio",        NO_MOVIMIENTO },
    { -0.2595f,  0.3361f,  0.00f, "Cejaizqenmedio",        MOVIMIENTO_CEJA_IZQUIERDA },
    {  0.4219f,  0.8808f,  0.00f, "Frenteder",             NO_MOVIMIENTO },
    { -0.6397f, -0.5551f, -0.03f, "Mandibulaizq",          NO_MOVIMIENTO },
    {  0.0977f, -0.0805f,  0.08f, "Narizderarriba",        NO_MOVIMIENTO },
    { -0.4973f, -0.7125f, -0.02f, "Barbillaizq",           NO_MOVIMIENTO },
    { -0.1789f,  0.2623f,  0.02f, "Ojocircunferenciaizq",  NO_MOVIMIENTO },
    {  0.0280f, -0.5620f,  0.00f, "Mentonarriba",          MOVIMIENTO_BOCA },
    {  0.1195f, -0.1725f,  0.08f, "Narizderabajo",         NO_MOVIMIENTO },
    { -0.1256f,  0.4026f,  0.02f, "Cejaizqdentro",         MOVIMIENTO_CEJA_IZQUIERDA },
    {  0.3728f, -0.4693f,  0.00f, "Bocaderesquina",        MOVIMIENTO_BOCA },
    { -0.2527f, -0.8664f,  0.00f, "Mentonabajoizq",        NO_MOVIMIENTO },
    {  0.0229f,  0.9500f,  0.00f, "Frentecentro",          NO_MOVIMIENTO },
    {  0.6819f, -0.5614f, -0.03f, "Mandibulader",          NO_MOVIMIENTO },
    {  0.0281f, -0.9500f,  0.00f, "MentonPunta",           NO_MOVIMIENTO },
    {  0.1710f,  0.4163f,  0.02f, "Cejaderdentro",         MOVIMIENTO_CEJA_DERECHA },
    {  0.6107f, -0.0899f, -0.03f, "Pomuloder",             NO_MOVIMIENTO },
    {  0.3015f, -0.8722f,  0.00f, "Mentonderabajo",        NO_MOVIMIENTO },
    {  0.1028f,  0.2287f,  0.03f, "Narizenmedioder",       NO_MOVIMIENTO },
    {  0.4996f,  0.0338f, -0.04f, "Cacheteder3",           MOVIMIENTO_BOCA_DERECHA },
    {  0.5428f, -0.7190f, -0.02f, "Mentoderlad",           NO_MOVIMIENTO },
    { -0.0378f,  0.2306f,  0.03f, "Centrascentro",         NO_MOVIMIENTO },
    { -0.2511f,  0.2499f,  0.00f, "Cejaabajoizq2",         NO_MOVIMIENTO },
    {  0.2794f,  0.2499f,  0.00f, "Cejaabajoder2",         NO_MOVIMIENTO }
};

static const int conexiones[TOTAL_ARISTAS][2] = {
    {3,9},{6,3},{6,9},{6,14},{14,17},{14,45},{23,26},{9,26},{9,23},{14,23},
    {23,34},{34,37},{20,0},{40,0},{37,40},{20,23},{17,23},{17,20},{11,46},
    {54,46},{46,51},{31,43},{26,46},{23,31},{51,0},{4,0},{66,4},{54,0},
    {54,4},{11,54},{9,11},{63,15},{15,12},{63,60},{18,15},{60,15},{60,18},
    {3,57},{47,57},{3,54},{57,54},{57,60},{47,60},{42,58},{61,42},{55,1},
    {2,1},{53,2},{36,53},{49,53},{49,1},{15,1},{49,15},{64,61},{41,42},
    {41,61},{29,61},{29,64},{55,61},{55,58},{36,55},{28,53},{22,53},{19,49},
    {32,29},{35,32},{12,35},{15,64},{38,7},{27,29},{38,29},{18,27},{24,29},
    {24,41},{29,41},{24,27},{63,49},{66,63},{66,49},{4,16},{16,19},{19,22},
    {13,22},{16,13},{0,16},{8,10},{10,13},{13,28},{13,25},{25,28},{28,36},
    {5,8},{5,10},{5,16},{20,5},{0,5},{5,39},{17,39},{25,39},{21,18},
    {60,21},{21,24},{44,24},{47,24},{44,47},{44,41},{54,60},{45,48},{48,39},
    {33,30},{52,33},{39,52},{39,33},{48,50},{33,55},{30,55},{28,30},{52,55},
    {56,59},{39,59},{59,55},{52,59},{50,56},{59,62},{62,65},{65,58},
    {39,30},{14,9},{43,0},{7,15},
    {11,57},{47,54},{24,54},{44,60},{41,60},{48,56},{50,59},{62,63},
    {0,67},{1,53},{1,64},{2,55},{3,11},{4,19},{5,17},{7,18},{7,27},{7,68},
    {8,25},{8,39},{10,16},{10,25},{11,26},{12,64},{15,68},{16,22},{17,45},{17,48},
    {19,53},{19,66},{20,34},{20,37},{20,40},{21,27},{21,47},{22,28},{25,30},{26,31},
    {27,38},{30,36},{31,46},{32,64},{35,64},{39,50},{39,56},{43,46},{43,67},{46,67},
    {51,67},{53,55},{54,63},{55,62},{55,64},{55,65},{58,61}
};

static const int triangulos[][3] = {
    {0,4,16}, {0,4,54}, {0,5,16}, {0,5,20}, {0,40,67}, {0,51,67},
    {0,51,54}, {0,20,40}, {1,2,53}, {1,2,55}, {1,15,64}, {1,15,49},
    {1,49,53}, {1,55,64}, {2,53,55}, {3,6,9}, {3,9,11}, {3,11,54},
    {3,54,57}, {4,16,19}, {4,19,66}, {4,54,66}, {5,8,10}, {5,8,39},
    {5,10,16}, {5,17,39}, {5,17,20}, {6,9,14}, {7,18,68}, {7,18,27},
    {7,27,38}, {7,38,68}, {8,25,39}, {8,10,25}, {9,11,26}, {9,14,23},
    {9,23,26}, {10,13,16}, {10,13,25}, {11,46,54}, {11,26,46}, {12,35,64},
    {12,35,68}, {12,15,64}, {12,15,68}, {13,16,22}, {13,22,28}, {13,25,28},
    {14,17,45}, {14,17,23}, {15,49,63}, {15,18,68}, {15,18,60}, {15,60,63},
    {16,19,22}, {17,39,48}, {17,45,48}, {17,20,23}, {18,21,27}, {18,21,60},
    {19,49,66}, {19,49,53}, {19,22,53}, {20,34,37}, {20,37,40}, {20,23,34},
    {21,47,60}, {21,24,47}, {21,24,27}, {22,28,53}, {23,26,31}, {23,31,34},
    {24,41,44}, {24,44,47}, {24,27,29}, {24,29,41}, {25,28,30}, {25,30,39},
    {26,31,46}, {27,29,38}, {28,36,53}, {28,30,36}, {29,32,64}, {29,32,38},
    {29,41,61}, {29,61,64}, {30,33,39}, {30,33,55}, {30,36,55}, {31,34,37},
    {31,37,43}, {31,43,46}, {32,35,64}, {32,35,38}, {33,52,55}, {33,39,52},
    {35,38,68}, {36,53,55}, {37,40,43}, {39,48,50}, {39,50,56}, {39,52,59},
    {39,56,59}, {40,43,67}, {41,42,61}, {42,58,61}, {43,46,67}, {46,51,67},
    {46,51,54}, {47,57,60}, {49,63,66}, {52,55,59}, {54,57,60}, {54,60,63},
    {54,63,66}, {55,62,65}, {55,58,65}, {55,58,61}, {55,59,62}, {55,61,64}
};

typedef struct { float dx, dy; } Delta;
static const Delta delta_feliz[6]   = { {0,0}, {0,0}, {0,0}, {0,0.04f}, {0,0.05f}, {0,0.05f} };
static const Delta delta_enojado[6] = { {0,0}, {0.015f,-0.05f}, {-0.015f,-0.05f}, {0,-0.015f}, {0,0}, {0,0} };
static const Delta delta_triste[6]  = { {0,0}, {0,0.045f}, {0,0.045f}, {0,-0.05f}, {0,0}, {0,0} };
static const Delta delta_malo[6]    = { {0,0}, {0.025f,-0.065f}, {-0.025f,-0.065f}, {0,0.045f}, {-0.02f,0.07f}, {0.02f,0.07f} };

typedef struct { int idx; float dx, dy; } ModificacionNodo;
static const ModificacionNodo ajuste_feliz[]   = { {39, -0.03f, 0.05f}, {55,  0.03f, 0.05f} };
static const ModificacionNodo ajuste_enojado[] = { {39,  0.015f, 0.0f}, {55, -0.015f, 0.0f} };
static const ModificacionNodo ajuste_triste[]  = { {39,  0.0f, -0.05f}, {55,  0.0f, -0.05f} };
static const ModificacionNodo ajuste_malo[]    = { {39, -0.05f, 0.08f}, {55,  0.05f, 0.08f}, {30, 0.0f, -0.04f} };

static void conectar_enlace(int origen, int destino) {
    NodoVecino *nuevo = (NodoVecino *)malloc(sizeof(NodoVecino));
    if (!nuevo) return;
    nuevo->destino = destino;
    nuevo->sig = grafo[origen].adyacente;
    grafo[origen].adyacente = nuevo;
}

static void calcular_orientacion_cara_triangulo(Vertice p1, Vertice p2, Vertice p3, float *flecha) {
    float v1x = p2.x - p1.x, v1y = p2.y - p1.y, v1z = p2.z - p1.z;
    float v2x = p3.x - p1.x, v2y = p3.y - p1.y, v2z = p3.z - p1.z;

    flecha[0] = v1y * v2z - v1z * v2y;
    flecha[1] = v1z * v2x - v1x * v2z;
    flecha[2] = v1x * v2y - v1y * v2x;

    float len = sqrtf(flecha[0]*flecha[0] + flecha[1]*flecha[1] + flecha[2]*flecha[2]);
    if (len > 1e-5f) {
        flecha[0] /= len;
        flecha[1] /= len;
        flecha[2] /= len;
    }
}

static void cambiar_expresion(int estado) {
    const Delta *tabla = NULL;
    const ModificacionNodo *nodos_estado = NULL;
    int total_estado = 0;

    switch (estado) {
        case 1: tabla = delta_feliz;   nodos_estado = ajuste_feliz;   total_estado = 2; break;
        case 2: tabla = delta_enojado; nodos_estado = ajuste_enojado; total_estado = 2; break;
        case 3: tabla = delta_triste;  nodos_estado = ajuste_triste;  total_estado = 2; break;
        case 4: tabla = delta_malo;    nodos_estado = ajuste_malo;    total_estado = 3; break;
        default: break;
    }

    for (int i = 0; i < TOTAL_NODOS; i++) {
        float dx = tabla ? tabla[vertices_base[i].grupo].dx : 0.0f;
        float dy = tabla ? tabla[vertices_base[i].grupo].dy : 0.0f;
        grafo[i].x = vertices_base[i].x_base + dx;
        grafo[i].y = vertices_base[i].y_base + dy;
        grafo[i].h = (grafo[i].x + 1.0f) / 2.0f;
        grafo[i].v = (grafo[i].y + 1.0f) / 2.0f;
    }

    for (int a = 0; a < total_estado; a++) {
        int idx = nodos_estado[a].idx;
        grafo[idx].x += nodos_estado[a].dx;
        grafo[idx].y += nodos_estado[a].dy;
        grafo[idx].h = (grafo[idx].x + 1.0f) / 2.0f;
        grafo[idx].v = (grafo[idx].y + 1.0f) / 2.0f;
    }
}

void villano_grafo_init(void) {
    for (int i = 0; i < TOTAL_NODOS; i++) {
        grafo[i].x = vertices_base[i].x_base;
        grafo[i].y = vertices_base[i].y_base;
        grafo[i].z = vertices_base[i].z_base;
        grafo[i].h = (grafo[i].x + 1.0f) / 2.0f;
        grafo[i].v = (grafo[i].y + 1.0f) / 2.0f;
        grafo[i].adyacente = NULL;
    }
    for (int i = 0; i < TOTAL_ARISTAS; i++) {
        conectar_enlace(conexiones[i][0], conexiones[i][1]);
        conectar_enlace(conexiones[i][1], conexiones[i][0]);
    }

    Image img = GenImageColor(TEX_SIZE, TEX_SIZE, (Color){240, 238, 232, 255});
    for (int y = 0; y < TEX_SIZE; y++) {
        for (int x = 0; x < TEX_SIZE; x++) {
            float u = (float)x / TEX_SIZE;
            float v = 1.0f - (float)y / TEX_SIZE;
            Color c = {240, 238, 232, 255};

            float d_izq = sqrtf((u - 0.31f)*(u - 0.31f) + (v - 0.59f)*(v - 0.59f));
            float d_der = sqrtf((u - 0.69f)*(u - 0.69f) + (v - 0.59f)*(v - 0.59f));
            if (d_izq < 0.075f || d_der < 0.075f) {
                c = (Color){18, 18, 22, 255};
                if (d_izq < 0.025f || d_der < 0.025f) c = (Color){245, 70, 120, 255};
            }
            if (v > 0.26f && v < 0.33f && u > 0.34f && u < 0.66f) {
                c = (Color){225, 65, 115, 255};
            }
            float du = 0.18f, dv = -0.17f;
            float t = ((u - 0.22f)*du + (v - 0.67f)*dv) / (du*du + dv*dv);
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            float dist = sqrtf(powf(u - (0.22f + t*du), 2) + powf(v - (0.67f + t*dv), 2));
            if (dist < 0.011f) c = (Color){165, 25, 65, 255};

            ImageDrawPixel(&img, x, y, c);
        }
    }
    tex_villano = LoadTextureFromImage(img);
    UnloadImage(img);

    expresion_actual = 0;
    frames_golpe = 0;
    cambiar_expresion(0);
}

void villano_mostrar_expresion(int estado) {
    expresion_actual = estado;
    if (frames_golpe == 0) {
        cambiar_expresion(estado);
    }
}

void villano_golpeado(int frames) {
    frames_golpe = frames;
    cambiar_expresion(2); /* Enojo / dolor */
}

void villano_actualizar_golpe(void) {
    if (frames_golpe > 0) {
        frames_golpe--;
        if (frames_golpe == 0) {
            cambiar_expresion(expresion_actual);
        }
    }
}

int villano_esta_golpeado(void) {
    if (frames_golpe > 0) {
        return 1;
    } else {
        return 0;
    }
}

void villano_reiniciar_expresion(void) {
    frames_golpe = 0;
    expresion_actual = 0;
    cambiar_expresion(0);
}

void villano_dibujar(Vector3 posicion, float escala, int modo_solido) {
    int total_triangulos = sizeof(triangulos) / sizeof(triangulos[0]);
    float flecha[3];

    rlPushMatrix();
        rlTranslatef(posicion.x, posicion.y, posicion.z);
        rlScalef(escala, escala, escala);

        if (modo_solido) {
            rlSetTexture(tex_villano.id);
            rlBegin(RL_TRIANGLES);
                if (villano_esta_golpeado()) {
                    rlColor4ub(255, 130, 145, 255);
                } else {
                    rlColor4ub(235, 225, 230, 255);
                }
                for (int i = 0; i < total_triangulos; i++) {
                    int v0 = triangulos[i][0], v1 = triangulos[i][1], v2 = triangulos[i][2];
                    calcular_orientacion_cara_triangulo(grafo[v0], grafo[v1], grafo[v2], flecha);
                    rlNormal3f(flecha[0], flecha[1], flecha[2]);

                    rlTexCoord2f(grafo[v0].h, 1.0f - grafo[v0].v);
                    rlVertex3f(grafo[v0].x, grafo[v0].y, grafo[v0].z);

                    rlTexCoord2f(grafo[v1].h, 1.0f - grafo[v1].v);
                    rlVertex3f(grafo[v1].x, grafo[v1].y, grafo[v1].z);

                    rlTexCoord2f(grafo[v2].h, 1.0f - grafo[v2].v);
                    rlVertex3f(grafo[v2].x, grafo[v2].y, grafo[v2].z);
                }
            rlEnd();
            rlSetTexture(0);
        } else {
            rlBegin(RL_LINES);
                rlColor4ub(240, 80, 120, 255);
                for (int i = 0; i < TOTAL_ARISTAS; i++) {
                    int o = conexiones[i][0], d = conexiones[i][1];
                    rlVertex3f(grafo[o].x, grafo[o].y, grafo[o].z);
                    rlVertex3f(grafo[d].x, grafo[d].y, grafo[d].z);
                }
            rlEnd();
        }
    rlPopMatrix();
}

void villano_liberar_memoria(void) {
    UnloadTexture(tex_villano);
    for (int i = 0; i < TOTAL_NODOS; i++) {
        NodoVecino *act = grafo[i].adyacente;
        while (act) {
            NodoVecino *sig = act->sig;
            free(act);
            act = sig;
        }
        grafo[i].adyacente = NULL;
    }
}
