#ifndef __SCHEDULER_H
#define __SCHEDULER_H

#include "main.h"

void Scheduler_flag_Set(uint8_t flag);

void System_Init(void);
void Scheduler_Init(void);
void Scheduler(void);

#endif /* __SCHEDULER_H */
