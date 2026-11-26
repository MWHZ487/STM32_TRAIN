#include "main.h"
#include "key.h"
#include "stdio.h"
#include "stdlib.h"
#include "motor.h"
#include "pid.h"
#include "oled.h"

typedef enum
{
    KEY_MODE1 = 1,
    KEY_MODE2 = 3,
    KEY_MODE3 = 0
}KEY_MODE_t;
//如果复杂一点的话就会有用

volatile KEY_MODE_t g_key_mode = KEY_MODE1;
volatile int32_t g_rpm = 0;
volatile int32_t g_now_pos = 0;
volatile int32_t g_target_pos = 0;
PID_t g_rpm_pid;
PID_t g_pos_pid;

int main(void)
{
    MOTOR_Init();
    KEY_Init();
    OLED_Init();
    OLED_Clear();
    ENCODER_Init();
    PID_Init(&g_rpm_pid, 0.01, 0.001, 0.0001, 300, 300);
    PID_Init(&g_pos_pid, 0.01, 0.001, 0.0001, 300, 300);
    HAL_TIM_Base_Start_IT(&htim1);

    while(1)
    {
        if (KEY_GetEvent(0))
        {
            g_key_mode = KEY_MODE1;
            g_target_pos += g_key_mode * (int32_t)ENC_PPR;
        }
        if (KEY_GetEvent(1))
        {
            g_key_mode = KEY_MODE2;
            g_target_pos += g_key_mode * (int32_t)ENC_PPR;
        }
        if (KEY_GetEvent(2))
        {
            g_key_mode = KEY_MODE3;
            ENCODER_ResetPosition();
            PID_Reset(&g_rpm_pid);
            PID_Reset(&g_pos_pid);
            g_target_pos = 0;
            MOTOR_Stop();
        }

        OLED_ShowString(0, 0, "TGT", 16);
        OLED_ShowNum(28, 0, g_target_pos, 4, 16);
        OLED_ShowString(0, 2, "NOW", 16);
        OLED_ShowNum(28, 2, g_now_pos, 4, 16);

    }
    
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM_1) return;
    else
    {
        g_rpm = ENCODER_ReadRpm();
        g_now_pos = ENCODER_GetPosition();
        float u = PID_PositionCalc(&g_pos_pid, &g_rpm_pid, g_target_pos, g_now_pos, g_rpm, 300.0f);
        MOTOR_Set((int32_t)u);
    }
}