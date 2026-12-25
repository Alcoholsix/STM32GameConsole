#ifndef __KEY_H
#define __KEY_H

#include <stdbool.h>
#include "stm32f10x.h"

/*------------ 基础标志位 ------------*/
#define KEY_FLAG_HOLD           0x01
#define KEY_FLAG_DOWN           0x02
#define KEY_FLAG_UP             0x04
/*------------ 事件标志位 ------------*/
#define KEY_FLAG_SINGLE         0x08
#define KEY_FLAG_DOUBLE         0x10
#define KEY_FLAG_LONG           0x20
/*---------- 长按重发标志位 ----------*/
#define KEY_FLAG_REPEAT         0x40

/* 高级事件时间阈值 (ms) */
#define KEY_TIME_LONG           300
#define KEY_TIME_REPEAT         100
#define KEY_TIME_DOUBLE         200

typedef enum
{
    KEY_NOTDOWN = 0,
    KEY_DOWN
} KEY_State;

typedef enum
{
    KEY_Test = 0,       // PA0

    KEY_Count
} KEY_TypeDef;

/* KEY 结构体 */
typedef struct
{
    GPIO_TypeDef *GPIOx;
    uint16_t Pin;
    BitAction ActLevel;     // Bit_RESET 表示按下低电平
} KEY_Struct;

void KEY_Init(void);
bool KEY_Check(KEY_TypeDef KEYx, uint8_t flag);
void KEY_Scan(void);

#endif /* __KEY_H */
