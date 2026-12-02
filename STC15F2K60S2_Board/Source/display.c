#include "board.h"
#include "display.h"

static unsigned char code digit_code[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90
};
static unsigned char code digit_select[4] = {0x80, 0x40, 0x20, 0x10};
static volatile unsigned char display_next[4] = {0xC0,0xC0,0xC0,0xC0};
static unsigned char display_front[4];
static unsigned char scan_index = 0;

void display_scan(void)
{
    unsigned char i, segments;
    /* 先关闭全部位选，再改段码，防止上一位残留造成重影。 */
    P2 |= 0xF0;
    /* 每轮四位扫描开始才换帧，避免一屏同时显示两次更新的数据。 */
    if (scan_index == 0) {
        for (i = 0; i < 4; ++i) display_front[i] = display_next[i];
    }
    segments = display_front[scan_index];
    SEG_LATCH = 0;
    for (i = 0; i < 8; ++i) {
        SEG_CLOCK = 0;
        SEG_SER = (segments & 0x80) != 0;
        SEG_CLOCK = 1;
        segments <<= 1;
    }
    /* 8 位从高位移入后锁存，再打开当前位；每次中断只扫描一位。 */
    SEG_LATCH = 1;
    SEG_LATCH = 0;
    P2 &= ~digit_select[scan_index];
    scan_index = (scan_index + 1) & 3;
}

unsigned char display_digit(unsigned char digit)
{
    return digit < 10 ? digit_code[digit] : SEG_BLANK;
}

/* 前台提交四字节后备帧，短临界区防止 ISR 读到半份新数据。 */
void display_publish(unsigned char *frame)
{
    bit saved_ea;
    saved_ea = EA; EA = 0;
    display_next[0] = frame[0];
    display_next[1] = frame[1];
    display_next[2] = frame[2];
    display_next[3] = frame[3];
    EA = saved_ea;
}
