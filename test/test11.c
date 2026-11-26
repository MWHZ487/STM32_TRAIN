#include <stdio.h>
#include <stdlib.h>
#include "oled.h"
#include "uart.h"
#include "key.h"
#include "motor.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

typeof enum
{
    STOP_Mode = 0,
    SPD_Mode = 1,
    POS_Mode = 2,
    ERR_Mode = 3,
}Mode_t;

Mode_t g_mode = SPD_Mode; //统一信息
uint8_t g_running = 0;
volatile int32_t g_now_rpm = 0;
volatile int32_t g_now_pos = 0;
volatile int32_t g_target_rpm = 0;
volatile int32_t g_target_pos = 0;
uint8_t data[32] = {0};
uint32_t g_time_last1 = 0;
uint32_t g_time_last2 = 0;
PID_t g_pid_spd;
PID_t g_pid_pos;


int main(void)
{
    OLED_Init();
    UART_Init();
    KEY_Init();
    MOTOR_Init();
    OLED_Clear();
    ENCODER_Init();
    HAL_TIM_Base_Start_IT(&htim1);

    while (1)
    {
        if (KEY_GetEvent(0))  //速度模式
        {
            g_mode = SPD_Mode; 
            PID_Reset(&g_pid_spd); 
            PID_Reset(&g_pid_pos);
            g_target_rpm = 150; //只要改变模式名称，然后设定速度
        }
        else if (KEY_GetEvent(1))  //位置模式
        {
            g_mode = POS_Mode; 
            PID_Reset(&g_pid_spd); 
            PID_Reset(&g_pid_pos);
            g_target_pos = 2*PPR;
        }
        else if (KEY_GetEvent(2))  //停止模式
        {
            g_mode = STOP_Mode; 
        }
        else g_mode = ERR_Mode;  //错误模式

        uint8_t n = UART_ReadFrame(data, sizeof(data) - 1) == 1;
        if (n > 0)
        {
            data[n] = '\0';
            if (data[0] == 'V')  //速度模式
            {
                g_mode = SPD_Mode;
                PID_Reset(&g_pid_spd); 
                PID_Reset(&g_pid_pos);
                g_target_rpm = atoi((char*)data[1]); //只要改变模式名称，然后设定速度
            }
            else if (data[0] == 'P')  //位置模式
            {
                g_mode = POS_Mode;
                PID_Reset(&g_pid_spd); 
                PID_Reset(&g_pid_pos);
                g_target_pos = atoi((char*)data[1]);
            }
            else if (data[0] == 'S')  //停止模式
            {
                g_mode = STOP_Mode;
            }
            else g_mode = ERR_Mode;  //错误模式
        }

        if (HAL_GetTick() - g_time_last > 100)
        {
            g_time_last = HAL_GetTick();
            OLED_ShowString(0, 0, "Mode", 16);
            OLED_ShowString(36, 0, g_mode == STOP_Mode ? "STOP" : g_mode == SPD_Mode ? "SPD" : g_mode == POS_Mode ? "POS" : "ERR", 16);
            OLED_ShowString(0, 16, "TARR", 16);
            OLED_ShowNum(36, 16, g_target_rpm, 4,16);
            OLED_ShowString(0, 32, "TARP", 16);
            OLED_ShowNum(36, 32, g_target_pos, 4,16);

        } 

        if (HAL_GetTick() - g_time_last2 > 100)


    }
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM1) return;
    else
    {
        switch (g_mode)
        {
            g_now_rpm = ENCODER_ReadRpm();
            g_now_pos = ENCODER_ReadPosition();
            case STOP_Mode:
                g_target_rpm = 0; //全部清掉
                g_target_pos = 0;
                PID_Reset(&g_pid_spd); 
                PID_Reset(&g_pid_pos);
                ENCODER_ResetPosition();
                MOTOR_Stop();
                break;
            case SPD_Mode: //计算
                int32_t u = PID_Calc(&g_pid_spd, g_target_rpm, g_now_rpm);
                MOTOR_Set(u);
                break;
            case POS_Mode:
                int32_t u = PID_PositionCalc(&g_pid_pos, &g_pid_spd, g_target_pos, g_now_pos, g_now_rpm, 300.0f);
                MOTOR_Set(u);
                break;
            case ERR_Mode:
                printf("ERR\r\n");
                break;
        }

    }
}