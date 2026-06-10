#ifndef MPAP_H
#define MPAP_H
#include"stm32f100xb.h"

int patron060[8][4]={
    {1,0,0,0},
    {1,1,0,0},
    {0,1,0,0},
    {0,1,1,0},
    {0,0,1,0},
    {0,0,1,1},
    {0,0,0,1},
    {1,0,0,1}
};
int patron600[8][4]={
    {1,0,0,0},
    {1,0,0,1},
    {0,0,0,1},
    {0,0,1,1},
    {0,0,1,0},
    {0,1,1,0},
    {0,1,0,0},
    {1,1,0,0}
};

typedef struct {
GPIO_TypeDef* puertoS; // Qué puerto es
uint16_t sensores[2];
GPIO_TypeDef* puertoM; // Qué puerto es
uint16_t motor[4];
int arribaAbajo;
int chequeo;
int angulo;
}barrera_t;


void Mpap_init(barrera_t*);
void Mpap(barrera_t*);
#endif

