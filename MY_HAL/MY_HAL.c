//检查i2c总线上的设备是否应答
uint8_t DeviceCheck(uint8_t addr, int n)
{
    for (addr = 1; addr < n; addr++)
    {
        if(HAL_I2C_IsDeviceReady(&addr, addr << 1, 3, 10) == 0)
        {
            char buf[0];
            sprintf(buf, "%02X", addr)
            OLED_ShowString(n * 40, 2, buf, 16)
            n++
        }
    }
}