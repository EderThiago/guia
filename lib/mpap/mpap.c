#include"mpap.h"
void Mpap_init(barrera_t* bar){
    for(int i=0; i<2;i++){
        if(bar->sensores[i]<8){
            bar->puertoS->CRL&=~(0xf<<(bar->sensores[i]));
            bar->puertoS->CRL|=(0x8<<(bar->sensores[i]));
            bar->puertoS->BSRR|=(1<<((bar->sensores[i])+16));
        }else{
            bar->puertoS->CRH&=~(0xf<<(bar->sensores[i]%8));
            bar->puertoS->CRH|=(0x8<<(bar->sensores[i]%8));
            bar->puertoS->BSRR|=(1<<((bar->sensores[i])+16));
        }
    }
    for(int i=0; i<4;i++){
        if(bar->motor[i]<8){
            bar->puertoM->CRL&=~(0xf<<(bar->motor[i]));
            bar->puertoM->CRL|=(0x1<<(bar->motor[i]));
        }else{
            bar->puertoM->CRH&=~(0xf<<(bar->motor[i]%8));
            bar->puertoM->CRH|=(0x4<<(bar->motor[i]%8));
        }
    }
    
}
void Mpap(barrera_t* bar){
    int pasos=(bar->angulo)/0.9;
    if(bar->arribaAbajo==1){
    for(int i=0;i<pasos; i++){
        for(int j=0;j<4;j++){
            bar->puertoM->BSRR|=(patron060[i][j]<<bar->motor[j]);
        }
    }
    
    }else{
    delay_ms(10000);
    for(int i=0;i<pasos; i++){
        for(int j=0;j<4;j++){
            bar->puertoM->BSRR|=(patron600[i][j]<<bar->motor[j]);
        }
    }
    }
    bar->chequeo=0;

}