#include "MainMenu.h"
#include "Hardware.h"

#include "UI/UI.h"
#include "Image/Image.h"

static uint8_t show_flag = 0;       // 菜单页显示状态机

/* 主菜单页面初始化 */
void MenuPage_Init(void)
{
    OLED_Clear();
    show_flag = S_Snake;
}

/* 主菜单页面显示 */
void MenuPage_show(void)
{
    // 图标三个起始位置：0，44，88
    // 中心选中 UI 框：42， 40， 48， 44

    /**
     * 按下 Key_Right, Key_Down 切换下一个
     * 按下 Key_Left, Key_Up 切换上一个
     */
    if (KEY_Check(KEY_Test, KEY_FLAG_SINGLE))
    {
        show_flag++;
    }
    if (show_flag > S_About) show_flag = S_Snake;

    /**
     * 单击 Key_Ok 进入当前所选的功能
     * 长按 Key_Back 进入欢迎界面
     */
    if (KEY_Check (KEY_Test, KEY_FLAG_LONG))
    {
        System_SetState(show_flag);
    }

    /************************** 主菜单显示 **************************/
    #define Site(x) ((x - show_flag + 1) * 44)  // 图像显示的 X 坐标位置

    OLED_ShowImage(Site(S_Snake),        4, 40, 40, Image_Snake);
    OLED_ShowImage(Site(S_Tetris),       4, 40, 40, Image_Tetris);
    OLED_ShowImage(Site(S_Sokoban),      4, 40, 40, Image_Sokoban);
    OLED_ShowImage(Site(S_detemined_1),  4, 40, 40, Image_About);
    OLED_ShowImage(Site(S_datemined_2),  4, 40, 40, Image_About);
    OLED_ShowImage(Site(S_Setting),      4, 40, 40, Image_Setting);
    OLED_ShowImage(Site(S_About),        4, 40, 40, Image_About);
    UI_DrawSelectBox(42, 0, 48, 44);    // 绘制菜单选中框

    switch (show_flag)
    {
    case S_Snake:
        OLED_Printf(0, 48, OLED_8X16, "===== Snake ====");
        OLED_ClearArea(0, 4, 40, 40);   // 清除开始位置残留
        break;

    case S_Tetris:
        OLED_Printf(0, 48, OLED_8X16, "==== Tetris ====");
        break;

    case S_Sokoban:
        OLED_Printf(0, 48, OLED_8X16, "==== Sokoban ===");
        break;

    case S_detemined_1:
        OLED_Printf(0, 48, OLED_8X16, "==== Dete1 ===");
        break;

    case S_datemined_2:
        OLED_Printf(0, 48, OLED_8X16, "==== Dete2 ===");
        break;

    case S_Setting:
        OLED_Printf(0, 48, OLED_8X16, "==== Setting ===");
        break;

    case S_About:
        OLED_Printf(0, 48, OLED_8X16, "=== About me ===");
        OLED_ClearArea(88, 4, 40, 40);  // 清除最后位置残留
        break;
    
    default:
        break;
    }

    OLED_Update();
}
