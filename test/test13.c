//有些bug没改


#include "main.h"
#include "stdlib"
#include "stdio.h"
#include "motor.h"
#include "pid.h"
#include "oled.h"
#include "key.h"

typedef enum{
    stop_state,
    key_spd,
    key_pos
}key_state_t;

key_state_t g_key_state = stop_state;

volatile int32_t g_target_rpm = 0;
volatile int32_t g_now_rpm = 0;
volatile int32_t g_now_pos = 0;
volatile int32_t g_target_pos = 0;
uint32_t g_time_last = 0;
uint32_t g_time_last2 = 0;
PID_t g_rpm_pid;
PID_t g_pos_pid;

int main(void)
{
    UART_Init();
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
       if (g_key_state == stop_state)
       {
        if (KEY_GetEvent(0))
        {
            g_key_state = key_spd;
            ENCODER_Reset();
            PID_ResetRpm(&g_rpm_pid);
            g_target_rpm = 200;
            MOTOR_Set(200);
        }
        else if (KEY_GetEvent(1))
        {
            g_key_state = key_spd;
            ENCODER_Reset();
            PID_ResetPosition(&g_rpm_pid);
            g_target_rpm = -200;
            MOTOR_Set(-200);
        }
        else if (KEY_GetEvent(2))
        {
            ENCODER_Reset();
            PID_ResetPosition(&g_pos_pid);
            g_key_state = key_pos;
            g_target_pos += PCC * 4;
        }

        if (HAL_GetTick() - g_time_last > 100)
        {
            g_time_last = HAL_GetTick();
            OLED_ShowString(0, 0, "mode", 16)
            OLED_ShowString(0, 2, "TARR", 16);
            OLED_ShowNum(36, 2, g_target_rpm, 4, 16);
            OLED_ShowString(0, 8, "TARP", 16);
            OLED_ShowNum(36, 8, g_target_pos, 4, 16);

            printf("TARR: %d, TARP: %d\n", g_target_rpm, g_target_pos);
            printf("NOWR: %d, NOWP: %d\n", g_now_rpm, g_now_pos);
        }


        if (g_key_state == key_spd || g_key_state == key_pos)
        {
            g_time_last2 = HAL_GetTick();
        }
        else if (HAL_GetTick() - g_time_last2 > 300)
        {
            g_key_state = stop_state;
            HAL_TogglePin(GPIO_PC13);
            
        }
    }
}



HAL_UART_Receive_DMA(&huart1, (uint8_t *)&g_rx_data, 1);  //接收中断信息
{
    int8_t data[32];
    uint32_t n = 0;
    n = UART_GetEvent(&huart1, data, 32);
    if (n > 0)
    {
        if data[0] == 'T'
        {
           g_key_state = key_spd;
           ENCODER_Reset();
           PID_ResetRpm(&g_rpm_pid);
           g_target_rpm = atoi(char*(data[1]));
           if g_target_rpm > 300 g_target_rpm = 300;
           if g_target_rpm < -300 g_target_rpm = -300;
        }

        if data[0] == 'Z'
        {
            g_key_state = stop_state;
            MOTOR_Set(0);
            PID_ResetRpm(&g_rpm_pid);
            PID_ResetPosition(&g_pos_pid);
            g_target_rpm = 0;
            g_target_pos = 0;
        }

        else print("ERR\n");
    }
}

HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM1) return;
    else
    {
        switch (g_key_state)
        {
            case key_spd:
                g_now_rpm = ENCODER_ReadRpm();
                g_now_pos = ENCODER_ReadPosition();
                int u = PID_Calc(&g_rpm_pid, g_target_rpm, g_now_rpm);
                MOTOR_Set(u);
                break;
            case stop_state:
                MOTOR_Set(0);
                PID_ResetRpm(&g_rpm_pid);
                PID_ResetPosition(&g_pos_pid);
                g_target_rpm = 0;
                g_target_pos = 0;
                break;
        }
    }
}