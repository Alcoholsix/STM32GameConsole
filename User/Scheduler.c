#include "Scheduler.h"
#include "Hardware.h"
#include "Timer.h"

#include "SoftWare.h"
#include "Test.h"

// 系统调度器状态机，系统状态定义在 main.h
static uint8_t Scheduler_flag = 0;      // 状态机当前状态
static uint8_t Scheduler_Last = 20;     // 状态机上态状态

static uint8_t Scheduler_Timer = 0;     // 调度器时钟计数器

/**
 * @brief   调度器状态机设置函数
 * @param flag  要置为的状态
 */
void Scheduler_flag_Set(System_State flag)
{
    Scheduler_flag = flag;
}

/* 系统初始化 */
void System_Init(void)
{
    Hardware_Init();        // 硬件初始化
    Timer_Init();           // 软件定时器初始化

    System_SecTimer = 0;
}

/* 调度器初始化 */
void Scheduler_Init(void)
{
    // 通过调度器时钟，页面停留三秒后退出
    static uint8_t Count = 128;
    OLED_Clear();
    while (System_SecTimer < 3)
    // for (;;)
    {
        OLED_Printf(0,  6, OLED_8X16, "____ 乔汪洋 ____");
        OLED_Printf(0, 44, OLED_8X16, "|______________|");
        OLED_Printf(0, 25, OLED_8X16, "##   WELCOME  ##");
        OLED_Printf(8, 40, OLED_8X16, "     GAME     ");
        OLED_Printf(0, 60, OLED_6X8, "######################");  // 进度条动画
        OLED_Printf(Count, 60, OLED_6X8, "                      ");
        OLED_Update();
    
        // 调度器初始化时，长按 OK 键，进入 Test 测试页面
        if(KEY_Check(KEY_Test, KEY_FLAG_LONG))
        {
            Scheduler_flag = S_Test;
        }
        Count--;
    }
}

/* 调度器函数 */
void Scheduler(void)
{
    // 页面调度
    switch (Scheduler_flag)
    {
        case S_Test:
            if(Scheduler_Last != Scheduler_flag)
            {
                Scheduler_Last = Scheduler_flag;
                Test_Init();
            }
            Test();
        break;
        
        case S_MainMenu:
            if(Scheduler_Last != Scheduler_flag)
            {
                Scheduler_Last = Scheduler_flag;
                MenuPage_Init();
            }
            MenuPage_show();
        break;
        
        case S_Snake:
        break;
        
        case S_Tetris:
        break;
        
        case S_Sokoban:
        break;
        
        case S_detemined_1:
        break;
        
        case S_datemined_2:
        break;
        
        case S_Setting:
        break;
        
        case S_About:
        break;
        
        default: break;
    }

    // // 状态机上态更新
    // Scheduler_Last = Scheduler_flag;

    // 5 分钟无操作，蜂鸣器提醒
    /* Code */
}
