/*PV 全局变量区（两个 PID_t + 目标位置/当前位置/当前转速）

  
while(1) 里的按键触发（按一次 KEY_GetEvent(0) 怎么更新目标位置）

  
HAL_TIM_PeriodElapsedCallback（10ms 中断回调）（采样 → 串级 PID 计算 → 电机输出）*/

//终端回调中用来进行状态机的操作，住函数循环进行电机驱动

PID_t g_pos;
PID_t g_speed;

float g_target_position = 0;
float g_now_position = 0;
float g_now_speed = 0;
float g_last_trigger = 0; //time
uint8_t g_state = 0;
float g_v_out = 0;

int main(void)
{
    PID_Init(&g_pos, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    PID_Init(&g_speed, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    while(1)
    {
        if (KEY_GetEvent(0) == 1) //按键触发
        {
            g_target_position += 3.0f * ENC_PPR;
        }
        
    }
    return 0;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance != TIM3) return;
    g_now_speed = ENCODER_ReadRpm();
    g_now_position = ENCODER_GetPosition();
    //计算目标速度？
    g_v_out = PID_PositionCalc(&g_pos, &g_speed, g_target_position, g_now_position, g_target_speed, g_now_speed);
    MOTOR_Set(g_v_out);
}