#include "board.h"
#include "led_effect.h"

/* 1 表示灯亮；板级驱动统一转换为低有效电平。
 * 累积灯：从一盏逐步填满，再逐盏退回全灭，共 16 帧。
 * 暗点：七亮一灭，暗点依次移动；双灯：相邻两灯循环追逐。
 * 分层灯：从两端向中心逐层点亮，再反向逐层熄灭。
 */
static unsigned char code fill[] = {
    0x01,0x03,0x07,0x0F,0x1F,0x3F,0x7F,0xFF,
    0x7F,0x3F,0x1F,0x0F,0x07,0x03,0x01,0x00
};
static unsigned char code dark[] = {0xFE,0xFD,0xFB,0xF7,0xEF,0xDF,0xBF,0x7F};
static unsigned char code chase[] = {0x03,0x06,0x0C,0x18,0x30,0x60,0xC0,0x81};
static unsigned char code layers[] = {0x81,0xC3,0xE7,0xFF,0xE7,0xC3,0x81,0x00};
#define LED_STEP_MS 200
static unsigned char mode = 0; /* 0 自动；1..4 固定四种灯效 */
static unsigned char effect = 0, step = 0;
static volatile unsigned int elapsed_ms = 0;


static void effect_output(void)
{
    unsigned char mask;
    if (effect == 0) mask = fill[step];
    else if (effect == 1) mask = dark[step];
    else if (effect == 2) mask = chase[step];
    else mask = layers[step];
    board_led_write(mask);
}

void led_effect_init(void)
{
    /* 调用时定时器尚未启动；上电立即显示第一帧。 */
    mode = 0; effect = 0; step = 0;
    elapsed_ms = 0;
    effect_output();
}

void led_effect_tick(void)
{
    /* 饱和计数避免主循环异常延迟时整数回绕；灯效不阻塞时钟。 */
    if (elapsed_ms < 1000) ++elapsed_ms;
}

void led_effect_poll(void)
{
    bit saved_ea, due;
    unsigned char length;
    saved_ea = EA; EA = 0;
    /* ISR 只累计时间，前台每满 200 tick 推进一步，不阻塞走时。 */
    due = elapsed_ms >= LED_STEP_MS;
    if (due) elapsed_ms -= LED_STEP_MS;
    EA = saved_ea;
    if (!due) return;
    /* 各花样的帧数不同；固定模式回到本花样，自动模式换下个花样。 */
    length = effect == 0 ? sizeof(fill) : sizeof(dark);
    if (++step >= length) {
        step = 0;
        if (mode == 0) effect = (effect + 1) % 4;
    }
    effect_output();
}

/* 仅正常走时页 K1 长按调用；切换后从新模式第一帧开始。 */
void led_effect_next(void)
{
    bit saved_ea;
    mode = (mode + 1) % 5;
    effect = mode == 0 ? 0 : mode - 1;
    step = 0;
    saved_ea = EA; EA = 0;
    elapsed_ms = 0;
    EA = saved_ea;
    effect_output();
}
