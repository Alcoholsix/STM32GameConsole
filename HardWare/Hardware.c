#include "Hardware.h"

/* 硬件初始化函数 */
void Hardware_Init(void)
{
    OLED_Init();
    LED_Init();
    KEY_Init();
}
