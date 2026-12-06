#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>
#define SOUND_D4    2937U
#define SOUND_F4   	3700U
#define SOUND_A4    4400U
#define SOUND_B4    4939U
void Sound_Init(void);
void Sound_Start(uint32_t pitch_x10);
void Sound_Stop(void);
#endif
