#include "main.h"
#include "OLED.h"
#include "KEY.h"
#include "UART.h"
#include "ENCODER.h"
#include "I2C.h"

uint32_t g_time_last = 0;
int32_t g_pos = 0;
static uint16_t g_arr = 999;

int main(void)
{
    char buf = {};
    uint16_t ccr = 0;
    OLED_Init();
    OLED_Clear();
    KEY_Init();
    ENCODER_Init();
    UART_Init();
    HAL_TIM_Base_Start_IT(&htim2);
    HART_Send("action\r\n");
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    while(1)
    {
        if (UART_ReadFrame(buf, sizeof(buf) - 1) == 1)
        {
            if (buf == "F250\r\n")
            {
                ccr = 250;
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, ccr);
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
            }
            else if (buf == "B250\r\n")
            {
                ccr = 250;
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, ccr);
            }
            else if(buf == "S\r\n")
            {
                ccr = 0;
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 300);
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 300);
            }
        }

    }
}

HAL_TIM_PeriodElapsedCallback(TIM2_IRQn)
{
    uint32_t s_time_now = HAL_GetTick();
    if (s_time_now - g_time_last >= 200)
    {
        g_pos = ENCODER_GetPosition();
        UART_Send(g_pos);
        g_time_last = s_time_now;
    }
    
}
