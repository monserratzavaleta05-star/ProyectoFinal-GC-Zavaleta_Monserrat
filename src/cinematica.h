#ifndef CINEMATICA_H
#define CINEMATICA_H

extern int fin_cinematica;   //cuando ya se vieron las 6 escenas       
//prototipos de cinematica.c
void cargar_cinematica(void);
void liberar_cinematica(void);
void iniciar_cinematica(void);
void actualizar_cinematica(float dt);
void dibujar_cinematica(void);
#endif
