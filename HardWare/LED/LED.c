#include "LED.h"

/* LED 引脚映射表 */
static const LED_Struct LED_Map[] = {
    { GPIOC, GPIO_Pin_13, Bit_RESET }      // LED_Test PC13 低电平点亮
};

/**
 * LED 初始化
 */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    for (uint8_t LEDx = 0; LEDx < LED_Count; LEDx++)
    {
        if (LED_Map[LEDx].GPIOx == GPIOA)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
        if (LED_Map[LEDx].GPIOx == GPIOB)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
        if (LED_Map[LEDx].GPIOx == GPIOC)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
        if (LED_Map[LEDx].GPIOx == GPIOD)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
        if (LED_Map[LEDx].GPIOx == GPIOE)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
        if (LED_Map[LEDx].GPIOx == GPIOF)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF, ENABLE);
    }

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    for (uint8_t LEDx = 0; LEDx < LED_Count; LEDx++)
    {
        GPIO_InitStructure.GPIO_Pin = LED_Map[LEDx].Pin;
        GPIO_Init(LED_Map[LEDx].GPIOx, &GPIO_InitStructure);
        LED_Set((LED_TypeDef)LEDx, LED_OFF);
    }
}

/**
 * @brief   设置 LED 亮灭状态
 * @param   LEDx 选择的 LED 灯珠
 * @param   state 当前 LED 状态设置 ( LED_OFF / LED_ON )
 */
void LED_Set(LED_TypeDef LEDx, LED_State state)
{
    BitAction level;
    if (LEDx >= LED_Count) return;

    if (state == LED_OFF)
        level = LED_Map[LEDx].ActLevel ? Bit_RESET : Bit_SET;
    else
        level = LED_Map[LEDx].ActLevel;

    GPIO_WriteBit(LED_Map[LEDx].GPIOx, LED_Map[LEDx].Pin, level);
}

/**
 * LED 软件定时操作执行函数
 */
void LED_Process(void)
{
    static uint16_t LED_Timer = 0;
    LED_Timer++;

    if (LED_Timer >= 500)   // 500ms 软件定时
    {
        LED_Timer = 0;
        /*----- Code -----*/
        
    }
}
