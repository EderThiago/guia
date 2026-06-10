#include"stm32f100xb.h"
#include"mpap.h"
int main(void){
RCC->APB2ENR|=RCC_APB2ENR_IOPCEN;
delay_init();
barrera_t bar;
bar.puertoM=GPIOA;
bar.puertoS=GPIOC;
bar.sensores[0]=12;
bar.sensores[1]=15;
bar.motor[0]=3;
bar.motor[1]=4;
bar.motor[2]=5;
bar.motor[3]=6;
bar.chequeo=0;
if(bar.puertoM==GPIOA){
    RCC->APB2ENR|=RCC_APB2ENR_IOPAEN;
}
if(bar.puertoM==GPIOB){
    RCC->APB2ENR|=RCC_APB2ENR_IOPBEN;
}
if(bar.puertoM==GPIOD){
    RCC->APB2ENR|=RCC_APB2ENR_IOPDEN;
}
if(bar.puertoM==GPIOE){
    RCC->APB2ENR|=RCC_APB2ENR_IOPEEN;
}

Mpap_init(&bar);

for(int i=0; i<2;i++){
    if(bar.sensores[i]>=10 && bar.sensores<=11){
        AFIO->EXTICR[3] |=  (0x2 << ((bar.sensores[0]%4)*4)); // EXTICR[0] controla EXTI0–3, y PA = 0000

    }else if(bar.sensores>=12 && bar.sensores<=15){

        AFIO->EXTICR[3] |=  (0x2 << ((bar.sensores[1]%4)*4));
}
}

EXTI->IMR  |= (1 <<  bar.sensores[0]);   // No enmascarar EXTI3 (dejar que EXTI3 sea interrupción)
EXTI->FTSR |= (1 <<  bar.sensores[0]);   
EXTI->RTSR &= ~(1 << bar.sensores[0]);  

EXTI->IMR  |= (1 <<  bar.sensores[0]);   // No enmascarar EXTI3 (dejar que EXTI3 sea interrupción)
EXTI->FTSR |= (1 <<  bar.sensores[0]);   
EXTI->RTSR &= ~(1 << bar.sensores[0]); 

NVIC_EnableIRQ(EXTI15_10_IRQn);
NVIC_SetPriority(EXTI15_10_IRQn, 0);

while(1){
if(bar.chequeo==1){
    Mpap(&bar);
}
}

}

void EXTI10_15_IRQHandler(void) {
    barrera_t bar;

    if (EXTI->PR & (1 << bar.sensores[0])) {    // Pregunto por bandera
        bar.chequeo=1;
        bar.arribaAbajo=1;   // Encender LED en PB2
        EXTI->PR |= (1 << bar.sensores[0]);     // Limpiar bandera de EXTI3
    }
     if (EXTI->PR & (1 << bar.sensores[1])) {    // Pregunto por bandera
        bar.chequeo=1;
        bar.arribaAbajo=0;   // Encender LED en PB2
        EXTI->PR |= (1 << bar.sensores[1]);     // Limpiar bandera de EXTI3
    }
}