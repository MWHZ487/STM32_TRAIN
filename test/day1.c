/*
题目要求是，通过串口接受控制命令，设置电机转数，并且将速度设置在0-500rpm之间

我们可以这样子设计函数
首先你用中断处理速度变化
然后还需要另一个串口改成uart mod，这个发送也放进去，用dma发送

变量，我们可能需 *BUF用来做力工，枚举命令作为信号，switch，

首先是：根据要求，有下面函数，速度模式改变，这个在主循环里面我们要进行速度的改变控制电机需要一个函数，信号接收
需要一个函数，用来处理传入的信号，这个就在中断里
*/
#define DEADZONE 400
#define ccr 999
#define Vmax 500

static volloti int data = []

void motor_control(int32_t speed)
{
    //这里还要使能通道，但是我没有cube
    
    if (speed >= 0)
    {
        speed = DEADZONE + speed;
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, speed);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
    }
    else
    {
        speed = DEADZONE - speed;
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, speed);
    }
}

uint32_t * target_set(uint32_t *p, uint32_t tar) //后面用hal_hart_receive转换，作为实参
{
    if (tar > 500) tar = 500;
    *p = &tar;
    //假设已经有tar，我们要用*p进行tar的修改
    return *p;
}

//那个收uart的函数这里就不写了，命名为uart_controlset()

int main(void)
{


    while(1)
    {
        data = uart_controlset()

    }
}


callback
{
    //if huart -> huart1
    now = gettick()
    if now - last = 50{
        target = target_set()
        motor_control(target)
    }

}