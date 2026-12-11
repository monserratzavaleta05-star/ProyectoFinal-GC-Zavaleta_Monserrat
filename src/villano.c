#include <math.h>
#include "raylib.h"
#include "rlgl.h"
#include "villano.h"
#include "monse.h"
#include "escenario.h"

#define TOTAL_NODOS 69
#define TOTAL_ARISTAS 185
#define TEX_WIDTH 128
#define TEX_HEIGHT 128
#define NO_MOVIMIENTO 0
#define MOVIMIENTO_CEJA_IZQUIERDA 1
#define MOVIMIENTO_CEJA_DERECHA  2
#define MOVIMIENTO_BOCA 3
#define MOVIMIENTO_BOCA_IZQUIERDA 4
#define MOVIMIENTO_BOCA_DERECHA 5

typedef struct NodoVecino { int destino; struct NodoVecino *sig; } NodoVecino;

typedef struct { float x, y, z; float h, v; NodoVecino *adyancente; } Vertice;

typedef struct { float x_base, y_base, z_base; const char *nombre; int grupo; } DatosPunto;

Vertice grafo[TOTAL_NODOS];

const DatosPunto vertices_base[TOTAL_NODOS] =
{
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

const int conexiones[TOTAL_ARISTAS][2] =
{
	{3,9},{6,3},{6,9},
	{6,14},{14,17},
	{14,45},
	{23,26},
	{9,26},
	{9,23},
	{14,23},
	{23,34},{34,37},
	{20,0},{40,0},{37,40},{20,23},{17,23},{17,20},{11,46},
	{54,46},{46,51},
	{31,43},{26,46},{23,31},
	{51,0},{4,0},{66,4},{54,0},
	{54,4},{11,54},{9,11},{63,15},
	{15,12},{63,60},{18,15},{60,15},{60,18},
	{3,57},{47,57},{3,54},{57,54},
	{57,60},{47,60},{42,58},{61,42},{55,1},
	{2,1},{53,2},{36,53},{49,53},{49,1},{15,1},{49,15},{64,61},{41,42},
	{41,61},{29,61},{29,64},{55,61},
	{55,58},{36,55},{28,53},{22,53},{19,49},
	{32,29},{35,32},{12,35},{15,64},{38,7},{27,29},{38,29},{18,27},{24,29},
	{24,41},{29,41},{24,27},{63,49},{66,63},{66,49},{4,16},{16,19},{19,22},
	{13,22},{16,13},{0,16},{8,10},{10,13},{13,28},{13,25},{25,28},{28,36},
	{5,8},{5,10},{5,16},{20,5},
	{0,5},{5,39},
	{17,39},
	{25,39},
	{21,18},
	{60,21},{21,24},{44,24},
	{47,24},{44,47},{44,41},{54,60},{45,48},{48,39},
	{33,30},{52,33},{39,52},
	{39,33},{48,50},{33,55},{30,55},{28,30},{52,55},
	{56,59},{39,59},{59,55},
	{52,59},{50,56},
	{59,62},{62,65},{65,58},
	{39,30},
	{14,9},{43,0},{7,15},

	{11,57},{47,54},{24,54},{44,60},{41,60},{48,56},
	{50,59},{62,63},

	{0,67},{1,53},{1,64},{2,55},{3,11},{4,19},{5,17},{7,18},{7,27},{7,68},
	{8,25},{8,39},{10,16},{10,25},{11,26},{12,64},{15,68},{16,22},{17,45},{17,48},
	{19,53},{19,66},{20,34},{20,37},{20,40},{21,27},{21,47},{22,28},{25,30},{26,31},
	{27,38},{30,36},{31,46},{32,64},{35,64},{39,50},{39,56},{43,46},{43,67},{46,67},
	{51,67},{53,55},{54,63},{55,62},{55,64},{55,65},{58,61}
};

const int triangulos[][3] =
{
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

#define TOTAL_TRIANGULOS (int)(sizeof(triangulos) / sizeof(triangulos[0]))

typedef struct { float dx, dy; } Delta;

Delta delta_feliz[6]   = { {0,0}, {0,0}, {0,0}, {0,0.04f}, {0,0.05f}, {0,0.05f} };
Delta delta_enojado[6] = { {0,0}, {0.015f,-0.05f}, {-0.015f,-0.05f}, {0,-0.015f}, {0,0}, {0,0} };
Delta delta_triste[6]  = { {0,0}, {0,0.045f}, {0,0.045f}, {0,-0.05f}, {0,0}, {0,0} };
Delta delta_malo[6]    = { {0,0}, {0.025f,-0.065f}, {-0.025f,-0.065f}, {0,0.045f}, {-0.02f,0.07f}, {0.02f,0.07f} };

typedef struct { int idx; float dx, dy; } ModificacionNodo;

const ModificacionNodo ajuste_feliz[]   = { {39, -0.03f, 0.05f}, {55,  0.03f, 0.05f} };
const ModificacionNodo ajuste_enojado[] = { {39,  0.015f, 0.0f}, {55, -0.015f, 0.0f} };
const ModificacionNodo ajuste_triste[]  = { {39,  0.0f, -0.05f}, {55,  0.0f, -0.05f} };
const ModificacionNodo ajuste_malo[]    = { {39, -0.05f, 0.08f}, {55,  0.05f, 0.08f}, {30, 0.0f, -0.04f} };

Villano villano;
int vida_villano = VIDAS_VILLANO;
Objeto *lista_sierras = NULL;
Model modelo_villano;
Texture2D textura_villano;
float destino_x[TOTAL_NODOS];
float destino_y[TOTAL_NODOS];

void calcular_normal_triangulo(Vertice p1, Vertice p2, Vertice p3, float *normal)
{
	float v1x = p2.x - p1.x, v1y = p2.y - p1.y, v1z = p2.z - p1.z;
	float v2x = p3.x - p1.x, v2y = p3.y - p1.y, v2z = p3.z - p1.z;
	normal[0] = v1y * v2z - v1z * v2y;
	normal[1] = v1z * v2x - v1x * v2z;
	normal[2] = v1x * v2y - v1y * v2x;
	float len = sqrtf(normal[0]*normal[0] + normal[1]*normal[1] + normal[2]*normal[2]);
	if (len > 1e-5f)
	{
		normal[0] /= len;
		normal[1] /= len;
		normal[2] /= len;
	}
}

void crear_vertice(int idx, float x, float y, float z)
{
	grafo[idx].x = x;
	grafo[idx].y = y;
	grafo[idx].z = z;
	grafo[idx].h = (x + 1.0f) / 2.0f;
	grafo[idx].v = (y + 1.0f) / 2.0f;
	grafo[idx].adyancente = NULL;
}

void conectar_unidireccional(int origen, int destino)
{
	NodoVecino *nuevo = (NodoVecino*)malloc(sizeof(NodoVecino));
	nuevo->destino = destino;
	nuevo->sig = grafo[origen].adyancente;
	grafo[origen].adyancente = nuevo;
}

void conectar(int a, int b)
{
	conectar_unidireccional(a, b);
	conectar_unidireccional(b, a);
}

void construir_grafo(void)
{
	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		crear_vertice(i, vertices_base[i].x_base, vertices_base[i].y_base, vertices_base[i].z_base);
	}
	for (int i = 0; i < TOTAL_ARISTAS; i++)
	{
		conectar(conexiones[i][0], conexiones[i][1]);
	}
}

void liberar_grafo(void)
{
	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		NodoVecino *actual = grafo[i].adyancente;
		while (actual != NULL)
		{
			NodoVecino *siguiente = actual->sig;
			free(actual);
			actual = siguiente;
		}
	}
}

void crear_textura_villano(void)
{
	Image imagen = GenImageColor(TEX_WIDTH, TEX_HEIGHT, WHITE);
	for (int i = 0; i < TEX_HEIGHT; i++)
	{
		for (int j = 0; j < TEX_WIDTH; j++)
		{
			float u = (float)j / (float)TEX_WIDTH;
			float v = (float)i / (float)TEX_HEIGHT;
			float r = 242.0f, g = 240.0f, b = 235.0f;
			float d_ojo_izq = sqrtf((u - 0.31f)*(u - 0.31f) + (v - 0.59f)*(v - 0.59f));
			float d_ojo_der = sqrtf((u - 0.69f)*(u - 0.69f) + (v - 0.59f)*(v - 0.59f));
			if (d_ojo_izq < 0.075f || d_ojo_der < 0.075f)
			{
				r = 15.0f; g = 15.0f; b = 15.0f;
				if (d_ojo_izq < 0.025f || d_ojo_der < 0.025f)
				{
					r = 255.0f; g = 105.0f; b = 165.0f;
				}
			}
			float du_i = u - 0.24f, dv_i = v - 0.47f;
			float dist_izq = sqrtf(du_i*du_i + dv_i*dv_i);
			float ang_izq = atan2f(dv_i, du_i);
			if (dist_izq < 0.09f && sinf(dist_izq * 110.0f - ang_izq) > 0.15f)
			{
				r = 250.0f; g = 100.0f; b = 160.0f;
			}
			float du_d = u - 0.76f, dv_d = v - 0.47f;
			float dist_der = sqrtf(du_d*du_d + dv_d*dv_d);
			float ang_der = atan2f(dv_d, du_d);
			if (dist_der < 0.09f && sinf(dist_der * 110.0f + ang_der) > 0.15f)
			{
				r = 250.0f; g = 100.0f; b = 160.0f;
			}
			if (v > 0.26f && v < 0.33f && u > 0.34f && u < 0.66f)
			{
				r = 240.0f; g = 85.0f; b = 150.0f;
			}

			float u1 = 0.22f, v1 = 0.67f;
			float u2 = 0.40f, v2 = 0.50f;
			float du = u2 - u1, dv = v2 - v1;
			float len2 = du * du + dv * dv;
			if (len2 > 1e-6f)
			{
				float t = ((u - u1) * du + (v - v1) * dv) / len2;
				if (t < 0.0f) t = 0.0f;
				if (t > 1.0f) t = 1.0f;
				float proj_u = u1 + t * du;
				float proj_v = v1 + t * dv;
				float dist_cicatriz = sqrtf((u - proj_u) * (u - proj_u) + (v - proj_v) * (v - proj_v));
				if (dist_cicatriz < 0.011f)
				{
					r = 175.0f; g = 35.0f; b = 95.0f;
				}
			}
			ImageDrawPixel(&imagen, j, TEX_HEIGHT - 1 - i,
			                (Color){ (unsigned char)r, (unsigned char)g, (unsigned char)b, 255 });
		}
	}
	ExportImage(imagen, "assets/textura_villano.png");
	textura_villano = LoadTextureFromImage(imagen);
	UnloadImage(imagen);
}

void cambiar_expresion_villano(int estado)
{
	if (estado == villano.expresion_actual) return;
	villano.expresion_actual = estado;
	Delta *tabla;
	const ModificacionNodo *ajustes = NULL;
	int n_ajustes = 0;
	switch (estado)
	{
		case 1: tabla = delta_feliz;   ajustes = ajuste_feliz;   n_ajustes = 2; break;
		case 2: tabla = delta_enojado; ajustes = ajuste_enojado; n_ajustes = 2; break;
		case 3: tabla = delta_triste;  ajustes = ajuste_triste;  n_ajustes = 2; break;
		case 4: tabla = delta_malo;    ajustes = ajuste_malo;    n_ajustes = 3; break;
		case 0: default: tabla = NULL; break;
	}
	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		float dx = 0.0f, dy = 0.0f;
		if (tabla != NULL)
		{
			dx = tabla[vertices_base[i].grupo].dx;
			dy = tabla[vertices_base[i].grupo].dy;
		}
		destino_x[i] = vertices_base[i].x_base + dx;
		destino_y[i] = vertices_base[i].y_base + dy;
	}
	for (int a = 0; a < n_ajustes; a++)
	{
		destino_x[ajustes[a].idx] += ajustes[a].dx;
		destino_y[ajustes[a].idx] += ajustes[a].dy;
	}
}

void poner_expresion_un_momento(int expresion)
{
	cambiar_expresion_villano(expresion);
	villano.tiempo_expresion = 1.0f;
}

void actualizar_morphing_villano(float dt)
{
	float avance = fminf(VELOCIDAD_MORPHING * dt, 1.0f);
	Mesh *malla = &modelo_villano.meshes[0];
	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		grafo[i].x += (destino_x[i] - grafo[i].x) * avance;
		grafo[i].y += (destino_y[i] - grafo[i].y) * avance;
		malla->vertices[i * 3 + 0] = grafo[i].x;
		malla->vertices[i * 3 + 1] = grafo[i].y;
		malla->vertices[i * 3 + 2] = grafo[i].z;
		malla->normals[i * 3 + 0] = 0.0f;
		malla->normals[i * 3 + 1] = 0.0f;
		malla->normals[i * 3 + 2] = 0.0f;
	}

	for (int t = 0; t < TOTAL_TRIANGULOS; t++)
	{
		float n[3];
		calcular_normal_triangulo(grafo[triangulos[t][0]], grafo[triangulos[t][1]], grafo[triangulos[t][2]], n);
		if (n[2] < 0.0f) { n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2]; }
		for (int k = 0; k < 3; k++)
		{
			int v = triangulos[t][k];
			malla->normals[v * 3 + 0] += n[0];
			malla->normals[v * 3 + 1] += n[1];
			malla->normals[v * 3 + 2] += n[2];
		}
	}

	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		float *n = &malla->normals[i * 3];
		float largo = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
		if (largo > 1e-5f) { n[0] /= largo; n[1] /= largo; n[2] /= largo; }
	}
	UpdateMeshBuffer(*malla, 0, malla->vertices, TOTAL_NODOS * 3 * sizeof(float), 0);
}

void cargar_villano(void)
{
	construir_grafo();
	crear_textura_villano();

	Mesh malla = { 0 };
	malla.vertexCount = TOTAL_NODOS;
	malla.triangleCount = TOTAL_TRIANGULOS;
	malla.vertices = (float *)MemAlloc(TOTAL_NODOS * 3 * sizeof(float));
	malla.normals = (float *)MemAlloc(TOTAL_NODOS * 3 * sizeof(float));
	malla.texcoords = (float *)MemAlloc(TOTAL_NODOS * 2 * sizeof(float));
	malla.colors = (unsigned char *)MemAlloc(TOTAL_NODOS * 4);
	malla.indices = (unsigned short *)MemAlloc(TOTAL_TRIANGULOS * 3 * sizeof(unsigned short));
	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		malla.texcoords[i * 2 + 0] = grafo[i].h;
		malla.texcoords[i * 2 + 1] = 1.0f - grafo[i].v;
	}
	for (int t = 0; t < TOTAL_TRIANGULOS; t++)
	{
		for (int k = 0; k < 3; k++) malla.indices
			[t * 3 + k] = (unsigned short)triangulos[t][k];
	}
	UploadMesh(&malla, true);
	modelo_villano = LoadModelFromMesh(malla);
	modelo_villano.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = textura_villano;
	reiniciar_villano();
	actualizar_morphing_villano(1.0f);
}

void liberar_villano(void)
{
	lista_sierras = borrar_lista(lista_sierras);
	UnloadModel(modelo_villano);
	UnloadTexture(textura_villano);
	liberar_grafo();
}

void reiniciar_villano(void)
{
	vida_villano = VIDAS_VILLANO;
	villano.posicion = (Vector3){ POSICION_TV_X, 0.95f * ESCALA_VILLANO, 0.0f };
	villano.expresion_actual = -1;
	cambiar_expresion_villano(EXPRESION_NEUTRO);
	villano.tiempo_expresion = 0.0f;
	villano.tiempo_sierra = TIEMPO_ENTRE_SIERRAS;
	villano.pelea_activa = 0;
	lista_sierras = borrar_lista(lista_sierras);
}

void actualizar_pelea_villano(float dt)
{

	villano.tiempo_sierra -= dt;
	if (villano.tiempo_sierra <= 0.0f)
	{
		lista_sierras = agregar_a_lista(lista_sierras, (Vector3){ villano.posicion.x - 0.77f * ESCALA_VILLANO - 0.6f, RADIO_SIERRA, 0.0f });
		poner_expresion_un_momento(EXPRESION_MALO);
		villano.tiempo_sierra = TIEMPO_ENTRE_SIERRAS;
	}

	if (villano.tiempo_expresion > 0.0f)
	{
		villano.tiempo_expresion -= dt;
		if (villano.tiempo_expresion <= 0.0f) cambiar_expresion_villano(vida_villano <= 2 ? EXPRESION_TRISTE : EXPRESION_NEUTRO);
	}

	Objeto *actual = lista_sierras;
	while (actual != NULL)
	{
		Objeto *siguiente = actual->sig;
		actual->posicion.x -= VELOCIDAD_SIERRA * dt;
		actual->giro += (VELOCIDAD_SIERRA / RADIO_SIERRA) * RAD2DEG * dt;
		BoundingBox caja = { { actual->posicion.x - RADIO_SIERRA, 0.0f, -0.3f }, { actual->posicion.x + RADIO_SIERRA, RADIO_SIERRA * 2, 0.3f } };
		if (CheckCollisionBoxes(caja, obtener_caja_monse()))
		{
			if (recibir_dano_monse()) poner_expresion_un_momento(EXPRESION_FELIZ);
			lista_sierras = quitar_de_lista(lista_sierras, actual);
		}
		else if (actual->posicion.x < INICIO_CUARTO_VILLANO - 8.0f)
		{
			lista_sierras = quitar_de_lista(lista_sierras, actual);
		}
		actual = siguiente;
	}
}

void golpear_villano(void)
{
	vida_villano--;
	poner_expresion_un_momento(EXPRESION_ENOJADO);
}

BoundingBox obtener_caja_villano(void)
{
	float medio_ancho = 0.77f * ESCALA_VILLANO;
	return (BoundingBox){ { villano.posicion.x - medio_ancho, 0.0f, -1.0f },
	                      { villano.posicion.x + medio_ancho, villano.posicion.y + 0.95f * ESCALA_VILLANO, 1.0f } };
}

void dibujar_villano(Vector3 posicion, float escala)
{

	aplicar_material(material_villano);
	Mesh *malla = &modelo_villano.meshes[0];
	for (int i = 0; i < TOTAL_NODOS; i++)
	{
		Vector3 punto = { posicion.x + grafo[i].x * escala,
		                   posicion.y + grafo[i].y * escala, posicion.z + grafo[i].z * escala };
		Vector3 normal = { malla->normals[i * 3], malla->normals[i * 3 + 1], malla->normals[i * 3 + 2] };
		Color c = calcular_luz(punto, normal, WHITE);
		malla->colors[i * 4 + 0] = c.r;
		malla->colors[i * 4 + 1] = c.g;
		malla->colors[i * 4 + 2] = c.b;
		malla->colors[i * 4 + 3] = 255;
	}
	UpdateMeshBuffer(*malla, 3, malla->colors, TOTAL_NODOS * 4, 0);
	rlDisableBackfaceCulling();
	rlPushMatrix();
	rlTranslatef(posicion.x, posicion.y, posicion.z);
	rlScalef(escala, escala, escala);
	DrawModel(modelo_villano, (Vector3){ 0, 0, 0 }, 1.0f, WHITE);
	rlPopMatrix();
	rlEnableBackfaceCulling();
}

void dibujar_sierras(void)
{
	aplicar_material(material_escenario);
	for (Objeto *s = lista_sierras; s != NULL; s = s->sig)
	{
		rlPushMatrix();
		rlTranslatef(s->posicion.x, s->posicion.y, s->posicion.z);
		rlRotatef(s->giro, 0, 0, 1);
		DrawCylinderEx((Vector3){ 0, 0, -0.06f }, (Vector3){ 0, 0, 0.06f }, RADIO_SIERRA, RADIO_SIERRA, 20, calcular_color_con_luz((Vector3){ 0 }, GRAY));
		for (int k = 0; k < 8; k++)
		{
			rlPushMatrix();
			rlRotatef(k * 45.0f, 0, 0, 1);
			dibujar_cubo_con_luz((Vector3){ RADIO_SIERRA, 0, 0 }, 0.2f, 0.12f, 0.08f, LIGHTGRAY);
			rlPopMatrix();
		}
		rlPopMatrix();
	}
}
