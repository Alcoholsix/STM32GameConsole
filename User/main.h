#ifndef __MAIN_H
#define __MAIN_H

#include "stm32f10x.h"

typedef enum
{
    S_MainMenu = 0,
    S_Snake,
    S_Tetris,
    S_Sokoban,
    S_detemined_1,
    S_datemined_2,
    S_Setting,
    S_About,

    S_Test = 21
} System_State;

extern uint8_t System_10msTimer;
extern uint8_t System_100msTimer;
extern uint8_t System_SecTimer;

void System_SetState(System_State state);

#endif /* __MAIN_H */
