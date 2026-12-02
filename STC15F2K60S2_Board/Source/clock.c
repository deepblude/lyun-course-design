#include "board.h"
#include "clock.h"

/* ISR 修改、前台读取的状态使用 volatile，防止编译器缓存旧值。 */
static volatile unsigned char clock_hour = 0, clock_minute = 0, clock_second = 0;
static volatile unsigned int clock_ms = 0;
static volatile bit clock_paused = 0;
static volatile unsigned int blink_ms = 0;
static volatile bit blink_visible = 1;

/* 基础 tick 约 1 ms；不是软件延时。暂停仅跳过时钟累计，闪烁仍运行。
 * 1000 tick -> 秒；60 秒 -> 分；60 分 -> 时；24 时 -> 0。
 * 保留原 Timer0 重装值，单 tick 约 0.9999819 ms，需实测 IRC 误差。
 */
void clock_tick(void)
{
    if (++blink_ms >= BLINK_MS) {
        blink_ms = 0;
        blink_visible = !blink_visible;
    }
    if (!clock_paused && ++clock_ms >= SECOND_MS) {
        clock_ms = 0;
        if (++clock_second >= 60) {
            clock_second = 0;
            if (++clock_minute >= 60) {
                clock_minute = 0;
                if (++clock_hour >= 24) clock_hour = 0;
            }
        }
    }
}

/* 关中断期间复制快照；恢复进入时的 EA，不能无条件开启中断。 */
void clock_read(ClockSnapshot *out)
{
    bit saved_ea;
    saved_ea = EA; EA = 0;
    out->hour = clock_hour;
    out->minute = clock_minute;
    out->second = clock_second;
    out->visible = blink_visible;
    EA = saved_ea;
}

/* 暂停与取值在同一临界区完成，校时显示和暂停时刻保持一致。 */
void clock_edit_begin(ClockSnapshot *out)
{
    bit saved_ea;
    saved_ea = EA; EA = 0;
    clock_paused = 1;
    out->hour = clock_hour;
    out->minute = clock_minute;
    out->second = clock_second;
    out->visible = blink_visible;
    EA = saved_ea;
}

/* 保存时、分，清零秒和不足一秒的计数，然后恢复走时。 */
void clock_save(unsigned char hour, unsigned char minute)
{
    bit saved_ea;
    saved_ea = EA; EA = 0;
    clock_hour = hour % 24;
    clock_minute = minute % 60;
    clock_second = 0;
    clock_ms = 0; /* 连亚秒一起清零，避免沿用旧计数立即进一秒。 */
    clock_paused = 0;
    EA = saved_ea;
}

void clock_blink_restart(void)
{
    bit saved_ea;
    saved_ea = EA; EA = 0;
    blink_ms = 0;
    blink_visible = 1;
    EA = saved_ea;
}
