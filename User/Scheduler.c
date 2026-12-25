#include "Scheduler.h"
#include "Hardware.h"
#include "Timer.h"

#include "SoftWare.h"
#include "Test.h"

/* 系统初始化 */
void System_Init(void)
{
    Hardware_Init();        // 硬件初始化
    Timer_Init();           // 软件定时器初始化
}

/* 调度器初始化 */
void Scheduler_Init(void)
{
    OLED_Clear();
    OLED_Printf(0, 0, OLED_8X16, "Hello world!");
    OLED_Update();
}

/* 调度器函数 */
void Scheduler(void)
{
    static uint8_t Scheduler_flag = 0;
    static uint8_t Scheduler_Last = 0;

    Scheduler_Last = Scheduler_flag;
    if (KEY_Check(KEY_Test, KEY_FLAG_DOUBLE))       // 双击按键切换
        Scheduler_flag++;
    if (Scheduler_flag >= 2) Scheduler_flag = 0;

    switch (Scheduler_flag)
    {
        case 0:
            if(Scheduler_Last != Scheduler_flag)
                Test_Init();
            Test();
            break;
        case 1:
            if(Scheduler_Last != Scheduler_flag)
                MenuPage_Init();
            MenuPage_show();
            break;
        
        default: break;
    }
}

/* 定时器中断代码 */
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus (TIM2, TIM_IT_Update) == SET)
    {
        KEY_Scan();
        
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);     // 清除标志位
    }
}
