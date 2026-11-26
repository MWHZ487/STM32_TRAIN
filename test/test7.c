#include "main.h"
#include "OLED.h"
#include "KEY.h"
#include "UART.h"
#include "stdlib.h"
#include "PID.h"
#include "ENCODER.h"
#include "I2C.h"
#include "MOTOR.h"

uint8_t g_light_state = 0; // 作为上报的标志位
uint8_t g_message_state = 0;
uint8_t g_power_state = 0;
uint8_t g_pid_state = 0;
uint32_t g_time_last_1 = 0;
uint32_t g_time_last_2 = 0;
uint32_t g_time_last_3 = 0;
uint32_t g_target_pos = 0;
uint32_t g_target_rpm = 0;
uint32_t g_v_out = 0;
uint32_t g_pos = 0;
uint32_t g_rpm = 0;
uint32_t data[32];

PID_t g_pid_rpm;
PID_t g_pid_pos;

int main(void)
{
    OLED_Init();
    OLED_Clear();
    KEY_Init();
    ENCODER_Init();
    UART_Init();
    MOTOR_Init();
    HAL_TIM_Base_Start_IT(&htim2);

    while(1)
    {  
        if (UART_ReadFrame(data, 32) == 1)
        {
            switch (data[0])
            {
                case'V':
                MOTOR_Init();
                g_power_state = 1;
                break;

                case'P':
                MOTOR_Init();
                g_power_state = 1;
                break;

                case'R':
                ENCODER_ResetPosition();
                g_target_pos = 0;
                break;

                default:
                UART_Send("ERR\r\n");
                break;
            }
            MOTOR_Set(g_v_out);
        }

        if (g_message_state == 1)
        {
            s_rpm = (int32_t)ENCODER_ReadRpm();
            s_pos = (int32_t)ENCODER_GetPosition();

            UART_Send("TV:%d,TP:%d,TR:%d,RP:%d\r\n",g_target_rpm,g_target_pos,s_rpm, s_pos);

            g_message_state = 0;
        }

        if (g_light_state == 1)
        {
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
            g_light_state = 0;
        }

    }
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM2) return;
    else
    {
        if (HAL_GetTick() - g_time_last_1 >= 50 && g_power_state == 1)
        {
            g_message_state = 1;
            g_time_last_1 = (int32_t)HAL_GetTick();
        }

        if (HAL_GetTick() - g_time_last_2 >= 200 && g_power_state == 1)
        {
            g_light_state = 1;
            g_time_last_2 = (int32_t)HAL_GetTick();
        }

        if (HAL_GetTick() - g_time_last_3 >= 10 && g_pid_state == 1)
        {
            g_time_last_3 = (int32_t)HAL_GetTick();
            if (data[0] == 'V')
            {
                (int32_t)s_target_rpm = atoi((char *)&data[1]);
                if (s_target_rpm > 300) s_target_rpm = 300;
                if (s_target_rpm < -300) s_target_rpm = -300;
                g_v_out = PID_Calc(&g_pid_rpm, s_target_rpm, g_rpm);
                g_pid_state = 0;
            }
            else if (data[0] == 'P')
            {
                (int32_t)s_target_pos = atoi((char *)&data[1]);
                g_target_pos = g_target_pos + s_target_pos;
                g_pos = ENCODER_GetPosition();
                g_v_out = PID_PositionCalc(&g_pid_pos, &g_pid_rpm, g_target_pos, g_pos);
                g_pid_state = 0;
            }
            else if (data[0] == 'R')
            {
                g_v_out = 0;
            }
        }
    }
}