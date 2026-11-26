#include "main.h"
#include "uart.h"
#include "stdio.h"
#include "stdlib.h"
#include "motor.h"

#define ARR 1000

uint8_t g_running = 0;
uint32_t g_ccr = 0;
uint8_t data[32] = {0};
uint32_t time_last1 = 0;
uint32_t time_last2 = 0;



int main(void)
{
    MOTOR_Init();
    UART_Init(&huart1);

    int32_t s_rpm = 0;

    while (1)
    {
        uint8_t n = UART_ReadFrame(data, sizeof(data) - 1);
        if (n > 0)
        {
            g_running = 1;
            data[n] = '\0';
            if (data[0] == 'M')
            {
                s_rpm = atoi((char*)&data[1]);
                g_ccr = (s_rpm / 60);
                MOTOR_Set((int32_t)g_ccr);
                if (s_rpm == 0)
                {
                    MOTOR_Stop();
                    g_running = 0;
                }
            }
            else
            {
                printf("Error\n");
            }

        }



        if (g_running == 1)
        {
            if (HAL_GetTick() - time_last1 >= 250)
            {
                HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
                time_last1 = HAL_GetTick();
            }
        }
        if (HAL_GetTick() - time_last2 >= 200)
            {
                printf("s_rpm:%d\n", s_rpm);
                time_last2 = HAL_GetTick();
            }

    }
}