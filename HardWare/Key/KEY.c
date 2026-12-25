#include "KEY.h"

/**
 * Key_Flag 按键标志位：
 * 
 * 7 FREE       最高位未定义
 * 6 REPEAT     长按时的重发
 * 5 LONG       长按
 * 4 DOUBLE     双击
 * 3 SINGLE     单击
 * 2 UP         按键松开瞬间
 * 1 DOWN       按键按下瞬间
 * 0 HOLD       按下置1，松开置0
 */
volatile uint8_t Key_Flag[KEY_Count];

static uint8_t PrevState[KEY_Count];        // 按键上次状态
static uint8_t CurrState[KEY_Count];        // 按键当前状态

static uint8_t Key_Advanced[KEY_Count];                // 高级事件状态机
static uint16_t Key_Timer[KEY_Count];        // 高级事件定时器

/* 按键引脚映射表 */
static const KEY_Struct KEY_Map[] = {
    { GPIOA, GPIO_Pin_0, Bit_RESET }      // KEY_Test PA0 按下低电平
};

/**
 * 按键初始化函数
 */
void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    for (uint8_t KEYx = 0; KEYx < KEY_Count; KEYx++)
    {
        if (KEY_Map[KEYx].GPIOx == GPIOA)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
        if (KEY_Map[KEYx].GPIOx == GPIOB)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
        if (KEY_Map[KEYx].GPIOx == GPIOC)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
        if (KEY_Map[KEYx].GPIOx == GPIOD)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
        if (KEY_Map[KEYx].GPIOx == GPIOE)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
        if (KEY_Map[KEYx].GPIOx == GPIOF)
            RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOF, ENABLE);
    }

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    for (uint8_t KEYx = 0; KEYx < KEY_Count; KEYx++)
    {
        GPIO_InitStructure.GPIO_Pin = KEY_Map[KEYx].Pin;
        GPIO_Init(KEY_Map[KEYx].GPIOx, &GPIO_InitStructure);
    }
}

/**
 * @brief   获取按键当前状态
 * @param   KEYx 需要检测的按键
 * @param   state 检测的按键状态
 * @return  返回当前按键按下(KEY_DOWN) 或未按下(KEY_NOTDOWN)
 */
static uint8_t KEY_GetState(KEY_TypeDef KEYx)
{
    if (GPIO_ReadInputDataBit(KEY_Map[KEYx].GPIOx, KEY_Map[KEYx].Pin)
        == KEY_Map[KEYx].ActLevel)
        return KEY_DOWN;                // 返回按键按下
    return KEY_NOTDOWN;                 // 返回按键未按下
}

/**
 * @brief   检测当前按键标志位
 * @param   KEYx 需要检测的按键
 * @param   flag 当前按键状态机标志位
 * @return  检测成功返回 true，否则 false
 */
bool KEY_Check(KEY_TypeDef KEYx, uint8_t flag)
{
    // 按位与位掩码，可以检测指定位为 1 或 0
    if (Key_Flag[KEYx] & flag)      // 指定位为 0 结果为 0， 指定位为 1，结果为位掩码本身
    {
        // 读取完成后清零指定标志位
        if (flag != KEY_FLAG_HOLD) Key_Flag[KEYx] = 0;
        return true;
    }
    return false;
}

/**
 * @brief   按键定时器扫描运行函数
 * @param   KEYx 需要设置的按键
 */
void KEY_ScanRun(KEY_TypeDef KEYx)
{
    // 按键状态读取
    PrevState[KEYx] = CurrState[KEYx];
    CurrState[KEYx] = KEY_GetState(KEYx);

    /****************** 基础事件检测 **********************/
    // 按键按下检测
    if (CurrState[KEYx] == KEY_DOWN)
        Key_Flag[KEYx] |= KEY_FLAG_HOLD;                // HOLD = 1
    else
        Key_Flag[KEYx] &= ~KEY_FLAG_HOLD;               // HOLD = 0
    
    // 按键按下瞬间：本次按下，上次未按下
    if (CurrState[KEYx] == KEY_DOWN && PrevState[KEYx] == KEY_NOTDOWN)
        Key_Flag[KEYx] |= KEY_FLAG_DOWN;                // DOWN = 1

    // 按键松开瞬间：上次按下，本次未按下
    if (CurrState[KEYx] == KEY_NOTDOWN && PrevState[KEYx] == KEY_DOWN)
        Key_Flag[KEYx] |= KEY_FLAG_UP;                  // UP = 1

    /****************** 高级事件检测 **********************/
    switch (Key_Advanced[KEYx])
    {
        // ------- 空闲状态，检测当前按键状态: 按下->S1 -------
        case 0:
            if (CurrState[KEYx] == KEY_DOWN)
            {
                Key_Timer[KEYx] = KEY_TIME_LONG;        // 设置长按时间阈值
                Key_Advanced[KEYx] = 1;
            }
            break;

        // ------- 按键已按下，检测长按时间阈值内是否松开判断: 长按置位LONG->S4 否则->S2 -------
        case 1:
            if (CurrState[KEYx] == KEY_NOTDOWN)
            {
                Key_Timer[KEYx] = KEY_TIME_DOUBLE;      // 设置双击时间阈值
                Key_Advanced[KEYx] = 2;
            }
            else if (Key_Timer[KEYx] == 0)
            {
                Key_Flag[KEYx] |= KEY_FLAG_LONG;        // 置位长按标志位
                Key_Timer[KEYx] = KEY_TIME_REPEAT;      // 设置重发时间阈值
                Key_Advanced[KEYx] = 4;
            }
            break;

        // ------- 按键松开，检测双击时间阈值判断: 按下置位DOUBLE->S3 否则置位SINGLE->S0 -------
        case 2:
            if (CurrState[KEYx] == KEY_DOWN)
            {
                Key_Flag[KEYx] |= KEY_FLAG_DOUBLE;      // 设置双击标志位
                Key_Advanced[KEYx] = 3;
            }
            else if (Key_Timer[KEYx] == 0)
            {
                Key_Flag[KEYx] |= KEY_FLAG_SINGLE;      // 设置单击标志位
                Key_Advanced[KEYx] = 0;
            }
            break;

        // ------- 双击完成后: 按键松开->S0 -------
        case 3:
            if (CurrState[KEYx] == KEY_NOTDOWN)         // 检测按键松开
            {
                Key_Advanced[KEYx] = 0;
            }
            break;

        // ------- 按键已长按，检测重发时间阈值: 重发置位REPEAT->S4 松开->S0 -------
        case 4:
            if (CurrState[KEYx] == KEY_NOTDOWN)
            {
                Key_Advanced[KEYx] = 0;
            }
            else if (Key_Timer[KEYx] == 0)
            {
                Key_Flag[KEYx] |= KEY_FLAG_REPEAT;      // 设置重发标志位
                Key_Timer[KEYx] = KEY_TIME_REPEAT;      // 重设重发时间阈值
                Key_Advanced[KEYx] = 4;
            }
            break;
        
        default: break;
    }
}

/**
 * 按键软件定时扫描函数
 */
void KEY_Scan(void)
{
    static uint8_t Scan_Timer = 0;                  // 系统按键扫描定时器
    static uint8_t KEYx = 0;                        // 按键枚举序列
    
    Scan_Timer++;
    for (KEYx = 0; KEYx < KEY_Count; KEYx++)        // 高级事件定时器计时
    {
        if (Key_Timer[KEYx] > 0) Key_Timer[KEYx]--;
    }

    if (Scan_Timer >= 20)                           // 20ms 软件定时扫描
    {
        Scan_Timer = 0;
        for (KEYx = 0; KEYx < KEY_Count; KEYx++)
        {
            KEY_ScanRun(KEYx);
        }
    }
}
