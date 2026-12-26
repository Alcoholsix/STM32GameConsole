#include "Test.h"
#include "Hardware.h"
#include "SoftWare.h"

/* 测试页面初始化 */
void Test_Init(void)
{
    OLED_Clear();
}

/* 测试函数 */
void Test(void)
{
    static uint8_t Curr_Box = 0;        // 选中框状态机
    static uint8_t Prev_Box = 0;

    // Test 页面，长按 Back 键，进入程序调度器
    if(KEY_Check(KEY_Test, KEY_FLAG_LONG))
    {
        System_SetState(S_MainMenu);
    }
    
    if (KEY_Check(KEY_Test, KEY_FLAG_SINGLE))
    {
        Prev_Box = Curr_Box;
        Curr_Box ++;
    }
    // 选中范围
    if (Curr_Box == 255) Curr_Box = 3;
    else if (Curr_Box >= 4) Curr_Box = 0;
    
    static uint8_t num = 0;
    if (Curr_Box == 2 && KEY_Check(KEY_Test, KEY_FLAG_LONG))
        num += 10;
    if (Curr_Box == 2 && KEY_Check(KEY_Test, KEY_FLAG_REPEAT))
        num += 10;
    
    /* show */
    OLED_ClearArea(0, Prev_Box * 16, 128, 16);      // 清除旧框
    OLED_Printf(1, 0, OLED_8X16, "Hello wrold!");
    OLED_Printf(1, 16, OLED_8X16, "乔任陈李席王唐侯");
    OLED_Printf(1, 32, OLED_8X16, "Num:%03d", num);
    OLED_Printf(1, 48, OLED_8X16, "乔汪洋，。");

    UI_DrawSelectBox(0, Curr_Box * 16, 16, 128);    // 绘制选中框
    OLED_Update();
}
