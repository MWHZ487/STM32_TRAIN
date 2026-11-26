#include "main.h"
#include "OLED.h"

void OLED_Init(void);
void OLED_ShowNumber(uint8_t number);

#define TIM3_ARR 999

typedef enum
{
    key_0 = 0,
    key_1 = 30,
    key_2 = 60,
    key_3 = 100,
} Key_State;

static volatile uint32_t g_pwm_number = 0;
static volatile Key_State g_key_state = key_0;

int main(void)
{
    uint32_t s_pwm_ccr = g_key_state * 10;
    OLED_Init();
    OLED_Clear();
    KEY_Init();
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

    while(1)
    {
        if (KEY_GetEvent(0) == 1)
        {
            OLED_Clear();
            switch(g_key_state)
            {
                case key_0: 
                {
                    g_key_state = key_1;
                    break;
                }
                case key_1: 
                {
                    g_key_state = key_2;
                    break;
                }
                case key_2: 
                {
                    g_key_state = key_3;
                    break;
                }
                case key_3: 
                {
                    g_key_state = key_0;
                    break;
                }
                default: break;
            }
            s_pwm_ccr = g_key_state * 10;
        }
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, s_pwm_ccr);
        OLED_ShowNumber(0, 0, s_pwm_state);
        OLED_ShoChar(16, 0, '%');
    }
    return 0;
}
