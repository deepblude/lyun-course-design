/* 独立诊断固件：显示 P1.0/ADC0 的原始 10 位 ADC 结果。
 * 弱上拉实验：不识别按键、不设阈值，P1.0 使用准双向模式并置1。
 * STC-ISP 内部 IRC 设为 11.0592 MHz。
 */
#include "board.h"
#include "display.h"
#include <intrins.h>
#define T0_RELOAD (65536UL - ((FOSC + 500UL) / 1000UL))
#define ADC_POWER 0x80
#define ADC_START 0x08
#define ADC_FLAG 0x10
#define ADC_TIMEOUT_MS 10
#define REFRESH_MS 100
static volatile unsigned int ticks = 0;
static unsigned int heartbeat = 0;

static unsigned int time_now(void)
{
    bit saved_ea;
    unsigned int value;
    saved_ea = EA; EA = 0;
    value = ticks;
    EA = saved_ea;
    return value;
}

static void test_timer_init(void)
{
    TR0 = 0;
    AUXR |= 0x80;
    TMOD &= 0xF0;
    TL0 = (unsigned char)T0_RELOAD;
    TH0 = (unsigned char)(T0_RELOAD >> 8);
    TF0 = 0; ET0 = 1; TR0 = 1; EA = 1;
}

void timer0_isr(void) interrupt 1
{
    display_scan();
    ++ticks;
    if (++heartbeat >= 500) {
        heartbeat = 0;
        BOARD_LED = !BOARD_LED;
    }
}

static void show_number(unsigned int value)
{
    unsigned char frame[4];
    frame[0] = display_digit((unsigned char)(value / 1000));
    frame[1] = display_digit((unsigned char)((value / 100) % 10));
    frame[2] = display_digit((unsigned char)((value / 10) % 10));
    frame[3] = display_digit((unsigned char)(value % 10));
    display_publish(frame);
}

static void show_timeout(void)
{
    unsigned char frame[4];
    frame[0] = frame[1] = frame[2] = frame[3] = SEG_DASH;
    display_publish(frame);
}

static void adc_init(void)
{
    /* 实验变量：P1.0 从仅输入改为准双向，置1以释放输入并请求弱上拉。
     * P1ASF 模拟功能启用后是否保留有效上拉，以本轮实测为准。
     * 不切换推挽模式，不周期性充电；P1.2 基准输入保持原保护配置。
     */
    P1M1 &= ~0x01;
    P1M0 &= ~0x01;
    P10 = 1;
    P1ASF |= 0x01; /* 仅启用 ADC0 模拟输入 */
    AUXR1 &= ~0x04; /* ADRJ=0：高八位在 ADC_RES，低两位在 ADC_RESL */
    EADC = 0; /* 完成标志采用主循环查询，不开 ADC 中断 */
    ADC_RES = 0;
    ADC_RESL = 0;
    ADC_CONTR = ADC_POWER; /* 通道0，速度位00：慢速转换 */
}

/* 返回成功/超时；以 Timer0 测超时，等待时仍扫描数码管。 */
static unsigned char adc_read(unsigned int *out)
{
    unsigned int started;
    started = time_now();
    ADC_CONTR = ADC_POWER | ADC_START;
    _nop_(); _nop_(); _nop_(); _nop_();
    while (!(ADC_CONTR & ADC_FLAG)) {
        if ((unsigned int)(time_now() - started) >= ADC_TIMEOUT_MS) {
            ADC_CONTR = ADC_POWER;
            return 0;
        }
    }
    *out = ((unsigned int)ADC_RES << 2) | (ADC_RESL & 3);
    ADC_CONTR &= ~ADC_FLAG;
    return 1;
}

void main(void)
{
    unsigned int started, last, value;
    board_init();
    board_led_write(0); /* U15 八灯关闭，避免干扰 ADC 观察 */
    show_number(2345); /* 弱上拉版本标识：开机约两秒显示2345 */
    test_timer_init();
    adc_init();
    started = time_now();
    while ((unsigned int)(time_now() - started) < 2000) {
        /* 给 ADC 电源充分稳定时间；此处中断仍正常刷新显示。 */
    }
    last = time_now() - REFRESH_MS;
    while (1) {
        if ((unsigned int)(time_now() - last) >= REFRESH_MS) {
            last = time_now();
            if (adc_read(&value)) show_number(value);
            else show_timeout();
        }
    }
}
