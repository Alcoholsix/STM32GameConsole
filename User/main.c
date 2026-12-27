#include "main.h"
#include "Scheduler.h"

#ifndef FAST_CODE
#define FAST_CODE
#endif /* FAST_CODE */

void FAST_CODE run(void);

static uint16_t System_Timer = 0;		// 系统时钟计数器

uint8_t System_10msTimer = 0;           // 系统 10ms 计数时钟，全局可调用
uint8_t System_100msTimer = 0;          // 系统 100ms 计数时钟，全局可调用
uint8_t System_SecTimer = 0;            // 系统 1s 计数时钟，全局可调用

/// @brief 系统状态设置
/// @param state 传入 state 改变调度器状态机 Scheduler_flag
void System_SetState(System_State state)
{
	Scheduler_flag_Set(state);
}

int main(void)
{
	System_Init();		// 系统初始化
	Scheduler_Init();	// 调度器初始化

	run();				// Launch the Scheduler

	return 0;
}

void FAST_CODE run(void)
{
	while (1)
	{
		Scheduler();
	}
}

/* 定时器中断代码 */
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus (TIM2, TIM_IT_Update) == SET)
    {
        /* 调度器时钟计数 */
        System_Timer++;
        System_10msTimer = System_Timer / 10;
        System_100msTimer = System_Timer / 100;
        if (System_Timer >= 1000)
        {
            System_Timer = 0;
            System_SecTimer++;
        }

        /* 按键扫描 */
        KEY_Scan();
        
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);     // 清除标志位
    }
}
