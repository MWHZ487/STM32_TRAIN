/*写 PV 全局变量 + void Led_Task(void)（放在 while(1) 里一直调用）：
初始状态：处于常灭模式（PC13 保持熄灭；提示：Blue Pill 板载 LED 高电平灭，HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET)）。
按键切换：每按一次 0 号键（KEY_GetEvent(0)），在「闪烁模式」和「常灭模式」之间来回切换。
闪烁模式：每隔 500ms 用 HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13) 翻转一次（必须用 HAL_GetTick() 非阻塞计时，不许用 HAL_Delay）。*/

void Led_Task(void);
typedef enum
{
    Light_open = 0,
    Light_close = 1,
} Light_State;

Light_State g_light_state = Light_close;

int main(void)
{
    while(1)
    {
        Led_Task();
    }
    return 0;
}

void Led_Task(void)
{
    int time_now = HAL_GetTick();
    static int time_last = 0;
    if (KEY_GetEvent(0) == 1) //按键触发
    {
        g_light_state = (g_light_state == Light_open) ? Light_close : Light_open;
    }
    if (g_light_state == Light_open)
    {
        if (time_now - time_last >= 500)
        {
            time_last = time_now;
            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
        }
    }
    else
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
    }
}