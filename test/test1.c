/*把刚才那段 PTD 枚举 + PV 变量改好后，顺便把 while(1) 里的按键切 3
 档 + 每 100ms 串口打印一次 敲出来发我，我帮你逐行批改。*/
 /*PTD/PV：key_t g_state + int32_t g_target_rpm + volatile float g_now_rpm + uint32_t g_last_trigger；

  
while(1)：① KEY_GetEvent(0/1/2) 改 g_state → ② switch (g_state) 给 g_target_rpm 赋值 → 
③ HAL_GetTick() 每 100ms printf 一次。*/

typedef enum{
    key_none = 0,
    KEY_1 = 100,
    KEY_2 = 200,
    KEY_3 = 300,
} key_t;
key_t g_state = key_none;

 volatile uint8_t g_print_flag = 0;
 uint32_t g_last_trigger;
 int32_t g_target_rpm;
 volatile float g_now_rpm;

 int main(void)
 {
    UART_Init(&huart1);
    KEY_Init();
    ENCODER_Init();
    MOTOR_Init();
    HAL_TIM_Base_Start_IT(&htim3);
    while(1)
    {
        if (KEY_GetEvent(0))
        {
            switch(g_state)
            {
                case KEY_1:
                    g_state = KEY_2;
                    break;
                case KEY_2:
                    g_state = KEY_3;
                    break;
                case KEY_3:
                    g_state = KEY_none;
                    break;
                default:
                    g_state = key_1;
                    break;
            }
            g_target_rpm = g_state;
            
        }
        if (g_print_flag == 1)
        {
            printf("g_target_rpm: %d\n", g_target_rpm);
            printf("g_now_rpm: %f\n", g_now_rpm);
            g_print_flag = 0;
        }
        
    }
 }



HAL_TIM_PeriodicCallback(&htim3)
{
    g_now_rpm = ENCODER_ReadRpm();
    uint32_t now = HAL_GetTick();
    if (now - g_last_trigger >= 100)
    {
            g_last_trigger = now;
            g_print_flag = 1;
    }

}











/*












 typedef enum {
    key_none = 0,
    KEY_1 = 100,
    KEY_2 = 200,
    KEY_3 = 300,
 } key_t;

 int32_t g_target_rpm;
 int32_t g_now_rpm;
 uint32_t g_last_trigger;

 int main(void)
 {
    UART_Init(&huart1);
    uint8_t message = UART_Receive(&huart1);
    
    while(1)
    {
        uint32_t now = HAL_GetTick();
        if (key_value == key_none && message != key_none) return;
        else
        {
            if (now - g_last_trigger >= 100)
            {
                g_last_trigger = now;
                if (message == KEY_1) key_value = KEY_1;
                else if (message == KEY_2) key_value = KEY_2;
                else if (message == KEY_3) key_value = KEY_3;
                else key_value = key_none;
                g_target_rpm = key_value;
            }
            MOTOR_Set(g_target_rpm);
        }
    }
 }
 