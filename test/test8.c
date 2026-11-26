#include "main.h"
#include "motor.h"
#include "key.h"
#include "uart.h"

uint8_t g_running = 0;

int main(void)
{
    uint32_t time_last = 0;


    KEY_Init();
    UART_Init(&huart1);
    MOTOR_Init();

    while(1)
    {
        if (KEY_GetEvent(0) == 1)
        {
            MOTOR_Set(200);
        }

        else if (KEY_GetEvent(1) == 1)
        {
            MOTOR_Set(-200);
        }
        
        else if (KEY_GetEvent(2) == 1)
        {
            MOTOR_Stop();
        }

        if (HAL_GetTick() - time_last >= 1000)
        {
            time_last = HAL_GetTick();
            printf("P_pos:%d,P_rpm:%d\n", g_pos, g_rpm);
        }

    }
}