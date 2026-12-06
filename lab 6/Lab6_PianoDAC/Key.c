#include "stm32f10x.h"
#include "Key.h"
void Key_Init(void){
    RCC->APB2ENR |= (1U << 3);
    GPIOB->BRR = (0x0FU << 6);
    GPIOB->CRL &= ~0xFF000000UL;
    GPIOB->CRL |=  0x88000000UL;
    GPIOB->CRH &= ~0x000000FFUL;
    GPIOB->CRH |=  0x00000088UL;
}
uint32_t Key_In(void){
    return (GPIOB->IDR >> 6) & 0x0FU;
}
