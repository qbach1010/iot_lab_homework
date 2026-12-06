#include "stm32f10x.h"
#include "DAC.h"
void DAC_Init(void){
    RCC->APB2ENR |= (1U << 2);
    GPIOA->BRR = 0x003FU;
    GPIOA->CRL &= ~0x00FFFFFFUL;
    GPIOA->CRL |= 0x00222222UL;
}
void DAC_Out(uint32_t data){
    data = data & 0x3FU;
    GPIOA->ODR = (GPIOA->ODR & ~0x3FU) | data;
}
