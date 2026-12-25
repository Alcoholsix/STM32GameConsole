#include "UI/UI.h"
#include "Hardware.h"

/**
 * @brief 绘制选中框
 * @param x 选中框起始横坐标（左上角）
 * @param y 选中框起始纵坐标（左上角）
 * @param height 选中框高度
 * @param width 选中框宽度
 */
void UI_DrawSelectBox(int16_t x, int16_t y, uint8_t height, uint8_t width)
{
    height -= 1;    // 保证显示不越界
    width -= 1;
    uint8_t R = 3;  // 圆角

    // 算出 8 个顶点
    // uint16_t x_ll = x;              // 最左边
    uint16_t x_ml = x + R;          // 中间靠左
    uint16_t x_mr = x + width - 3;  // 中间靠右
    uint16_t x_rr = x + width;      // 最右边

    // uint16_t y_uu = y;              // 最上边
    uint16_t y_mu = y + R;          // 中间靠上
    uint16_t y_md = y + height - R; // 中间靠下
    uint16_t y_dd = y + height;     // 最下边


    // 主线
    OLED_DrawLine(x_ml, y, x_mr, y);        // 上边
    OLED_DrawLine(x_ml, y_dd, x_mr, y_dd);  // 下边
    OLED_DrawLine(x, y_mu, x, y_md);        // 左边
    OLED_DrawLine(x_rr, y_mu, x_rr, y_md);  // 右边

    // 圆角线
    OLED_DrawLine(x_ml, y, x, y_mu);        // 左上
    OLED_DrawLine(x_mr, y, x_rr, y_mu);     // 右上
    OLED_DrawLine(x_rr, y_md, x_mr, y_dd);  // 右下
    OLED_DrawLine(x, y_md, x_ml, y_dd);     // 左下
}
