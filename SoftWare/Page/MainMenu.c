#include "MainMenu.h"
#include "SoftWare.h"

static uint8_t show_flag = 0;       // 菜单页显示状态机

/* 主菜单页面初始化 */
void MenuPage_Init(void)
{
    OLED_Clear();
    show_flag = 0;
}

/* 主菜单页面显示 */
void MenuPage_show(void)
{
    // 图标三个起始位置：0，44，89
    // 中心选中 UI 框：42， 40， 48， 44
    if (KEY_Check(KEY_Test, KEY_FLAG_SINGLE))
    {
        show_flag++;
    }
    if (show_flag >= 3) show_flag = 0;

    uint8_t Site_1 = (1 - show_flag) * 44;
    uint8_t Site_2 = (2 - show_flag) * 44;
    uint8_t Site_3 = (3 - show_flag) * 44;

    OLED_ShowImage(Site_1 , 4, 40, 40, Image_Snake);
    OLED_ShowImage(Site_2, 4, 40, 40, Image_Sokoban);
    OLED_ShowImage(Site_3, 4, 40, 40, Image_Setting);
    UI_DrawSelectBox(42, 0, 48, 44);
    if (show_flag == 0)
    {
        OLED_Printf(0, 48, OLED_8X16, "===== Snake ====");
        OLED_ClearArea(0, 4, 40, 40);   // 清除开始位置残留
    }
    else if (show_flag == 1)
    {
        OLED_Printf(0, 48, OLED_8X16, "==== Sokoban ====");
    }
    else if (show_flag == 2)
    {
        OLED_Printf(0, 48, OLED_8X16, "==== Setting =====");
        OLED_ClearArea(88, 4, 40, 40);  // 清除最后位置残留
    }
    OLED_Update();
}
