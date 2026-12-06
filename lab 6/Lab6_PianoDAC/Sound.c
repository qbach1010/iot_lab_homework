#include "stm32f10x.h"
#include "DAC.h"
#include "Sound.h"
#define TABLE_SIZE 64U
static const uint8_t SinTable[64] =
{
    32, 35, 38, 41, 44, 46, 49, 51,
    54, 56, 58, 59, 61, 62, 62, 63,
    63, 63, 62, 62, 61, 59, 58, 56,
    54, 51, 49, 46, 44, 41, 38, 35,
    32, 28, 25, 22, 19, 17, 14, 12,
     9,  7,  5,  4,  2,  1,  1,  0,
     0,  0,  1,  1,  2,  4,  5,  7,
     9, 12, 14, 17, 19, 22, 25, 28
};
volatile uint32_t index = 0U;
volatile uint32_t SoundEnabled = 0U;

static uint32_t Sound_CalcTicks(uint32_t pitch_x10){
    uint32_t denominator;
    denominator = TABLE_SIZE * pitch_x10;
    return (SystemCoreClock * 10U + denominator / 2U)
           / denominator;
}
void Sound_Init(void){
    uint32_t ticks;
    DAC_Init();
    SystemCoreClockUpdate();
    index = 0U;
    SoundEnabled = 0U;
    DAC_Out(0U);
    ticks = Sound_CalcTicks(SOUND_A4);
    SysTick->CTRL = 0U;
    SysTick->LOAD = ticks - 1U;
    SysTick->VAL = 0U;
    SysTick->CTRL =
          SysTick_CTRL_CLKSOURCE_Msk
        | SysTick_CTRL_TICKINT_Msk
        | SysTick_CTRL_ENABLE_Msk;
}
void Sound_Start(uint32_t pitch_x10){
    uint32_t ticks;
    if(pitch_x10 == 0U){
        Sound_Stop();
        return;
    }
    if(pitch_x10 < 100U || pitch_x10 > 20000U){
        return;
    }
    ticks = Sound_CalcTicks(pitch_x10);
    if(ticks < 2U || ticks > 0x1000000U){
        return;
    }
    SysTick->LOAD = ticks - 1U;
    SoundEnabled = 1U;
}
void Sound_Stop(void){
    SoundEnabled = 0U;
    DAC_Out(0U);
}

void SysTick_Handler(void){
    if(SoundEnabled != 0U){
        DAC_Out(SinTable[index]);
        index =
            (index + 1U) & 0x3FU;
    }
}
