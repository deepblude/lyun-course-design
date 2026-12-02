#include "board.h"
#include "timer.h"
#include "clock.h"
#include "display.h"
#include "keys.h"
#include "led_effect.h"

/* 1T：Timer0 每个系统时钟加一。1 ms 需要 11059.2 次，取整 11059。
 * 16 位溢出距离 = 65536 - 初值，因此初值 54477 = 0xD4CD。
 * +500 是除以 1000 前的四舍五入补偿；并不是额外延时。
 * STC15 模式 0 为 16 位自动重装，不能套传统 8051 的 13 位解释。
 */
#define T0_RELOAD (65536UL - ((FOSC + 500UL) / 1000UL))
static unsigned int heartbeat_ms = 0;

void timer0_init(void)
{
    TR0 = 0;
    AUXR |= 0x80; /* T0x12=1：采用系统时钟，不再除以 12。 */
    TMOD &= 0xF0; /* 仅清 Timer0 模式位，保留 Timer1 配置。 */
    TL0 = (unsigned char)T0_RELOAD;
    TH0 = (unsigned char)(T0_RELOAD >> 8);
    TF0 = 0;
    ET0 = 1; /* 允许 Timer0 中断；TR0 启动计数，EA 开放总中断。 */
    TR0 = 1;
    EA = 1;
}

/* 每约 1 ms 执行一次。ISR 不等待按键/ADC、不做日历运算。
 * 硬件自动重装，不在此重写 TH0/TL0；中断返回后主循环继续执行。
 */
void timer0_isr(void) interrupt 1
{
    display_scan();
    keys_sample();
    clock_tick();
    led_effect_tick();
    if (++heartbeat_ms >= BLINK_MS) {
        heartbeat_ms = 0;
        BOARD_LED = !BOARD_LED;
    }
}
