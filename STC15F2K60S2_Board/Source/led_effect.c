#include "board.h"
#include "led_effect.h"

/* 1 表示灯亮；板级输出层负责转换成 U15 的低有效电平。
 * 单灯往返不重复端点；汇聚/展开为 81->42->24->18->24->42。
 * 奇偶、全闪各交替四次，再进入下一种；自动模式循环整套序列。
 */
static unsigned char code flow[] = {1,2,4,8,16,32,64,128,64,32,16,8,4,2};
static unsigned char code converge[] = {0x81,0x42,0x24,0x18,0x24,0x42};
#define LED_STEP_MS 200
static unsigned char mode = 0; /* 0 自动；1..4 固定四种灯效 */
static unsigned char effect = 0, step = 0;
static volatile unsigned int elapsed_ms = 0;


static void effect_output(void)
{
    unsigned char mask;
    if (effect == 0) mask = flow[step];
    else if (effect == 1) mask = converge[step];
    else if (effect == 2) mask = (step & 1) ? 0x55 : 0xAA;
    else mask = (step & 1) ? 0 : 0xFF;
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
    length = effect == 0 ? 14 : (effect == 1 ? 6 : 8);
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
