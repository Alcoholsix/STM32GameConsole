#include "stm32f10x.h"
#include "Scheduler.h"

#ifndef FAST_CODE
#define FAST_CODE
#endif /* FAST_CODE */

void FAST_CODE run(void);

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
