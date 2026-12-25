#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"

typedef enum
{
    LED_OFF = 0,
    LED_ON
} LED_State;

typedef enum
{
    LED_Test = 0,       // PC13

    LED_Count
} LED_TypeDef;

/* LED 结构体 */
typedef struct
{
    GPIO_TypeDef *GPIOx;
    uint16_t Pin;
    BitAction ActLevel;     // Bit_RESET 表示低电平点亮
} LED_Struct;


void LED_Init(void);
void LED_Set(LED_TypeDef LEDx, LED_State state);
void LED_Process(void);

#endif /* __LED_H */
