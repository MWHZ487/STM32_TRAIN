/*不用现成驱动，用 HAL_I2C_Mem_Write / HAL_I2C_Mem_Read（句柄 &hi2c1，7 位地址 0x68）写两个函数：
void MPU_Init(void)：写 0x6B 寄存器为 0x00（唤醒），写 0x1C 寄存器为 0x00（±2g 量程）；
void MPU_Task(void)（放在 while(1) 里）：每 100ms 从 0x3B 连读 6 字节加速度原始数据，拼出 ax, ay, az 
并换算成 g（float）；printf 打印放大 100 倍后的整数（如 1.00g 打 100）；若 az 绝对值 < 0.5g（板子倾斜），点亮 PC13（低电平亮），否则熄灭。
*/

void MPU_Init(void)
{
    uint8_t val = 0x00;
    HAL_I2C_Mem_Write(&hi2c1, (0x68) << 1, 0x6B, I2C_MEMADD_SIZE_8BIT, &val);
    val = 0x00;
    HAL_I2C_Mem_Write(&hi2c1, (0x68) << 1, 0x1C, I2C_MEMADD_SIZE_8BIT, &val);
}

void MPU_Task(void)
{
    uint8_t buf[6];
    HAL_I2C_Mem_Read(&hi2c1, (0x68) << 1, 0x3B, I2C_MEMADD_SIZE_8BIT, buf, 6);
    ax = (int16_t)(buf[0] << 8 | buf[1]);
    ay = (int16_t)(buf[2] << 8 | buf[3]);
    az = (int16_t)(buf[4] << 8 | buf[5]);
    printf("ax: %d, ay: %d, az: %d\n", ax, ay, az);
}