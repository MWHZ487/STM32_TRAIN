#include<stdlib.h>

void Cmd_Process(void);

int32_t g_target_rpm;
int32_t g_now_rpm;
int32_t g_position;

/*收到串口一帧后：
收到 "V200\n"（或 "V-150\n"）→ 把 g_target_rpm 设成后面的数字；
收到 "S\n" → 打印当前转速 g_now_rpm 和累计位置 ENCODER_GetPosition()；
收到 "R\n" → 调 ENCODER_ResetPosition() 清零位置；
其他乱码 → 忽略或回 "ERR\n"，不能死机或越界。
*/

int main(void)
{
    Cmd_Process();
    return 0;
}


void Cmd_Process(void)
{
uint8_t  data[32];                                     /* 1. 准备一个最多装 31 字节的盒子 */
int message;
uint16_t n = UART_ReadFrame(data, sizeof(data) - 1);   /* 2. 去取一帧，n 是实际收到的字节数 */
if (n == 0) return;                                    /* 3. 没收到新数据就直接退出 */
data[n] = '\0';                                        /* 4. 在末尾补字符串结束符 */

if (data[0] == 'V')
{
    message = atoi((char *)&data[1]);
    g_target_rpm = message;
}

else if (data[0] == 'R') 
{
    ENCODER_ResetPosition();
}

else if (data[0] == 'S') 
{
    g_now_rpm = ENCODER_ReadRpm();
    g_position = ENCODER_GetPosition();
    printf("g_now_rpm: %d, g_position: %d\n", g_now_rpm, g_position);
}

else
{
    printf("ERR\n");
}
}