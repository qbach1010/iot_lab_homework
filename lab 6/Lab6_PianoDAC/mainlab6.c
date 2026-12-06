#include "stm32f10x.h"
#include "Key.h"
#include "Sound.h"
#include <stdint.h>
volatile uint32_t KeyCode = 0U;
volatile uint32_t ActivePitch = 0U;
static uint32_t Key_ToPitch(uint32_t key){
    switch(key){
        case 0x01U:
            return SOUND_D4;

        case 0x02U:
            return SOUND_F4;

        case 0x04U:
            return SOUND_A4;

        case 0x08U:
            return SOUND_B4;

        default:
            return 0U;
    }
}
int main(void){
    uint32_t NewPitch;
    Key_Init();
    Sound_Init();
    ActivePitch = 0U;
    while(1){
        KeyCode = Key_In();
        NewPitch = Key_ToPitch(KeyCode);
        if(NewPitch != ActivePitch){
            if(NewPitch == 0U){
                Sound_Stop();
            }
            else{
               
                Sound_Start(NewPitch);
            }
            ActivePitch = NewPitch;
        }
    }
}