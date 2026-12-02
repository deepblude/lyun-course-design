#ifndef PROJECT_BOARD_H
#define PROJECT_BOARD_H

/* 板级硬件集中定义；移植时优先修改本文件与 board.c。 */
#include "STC15F2K60S2.H"
#define FOSC 11059200UL
sbit BOARD_LED = P5^5;
sbit BUZZER = P4^0;
sbit RELAY = P3^5;
sbit LED_SER = P0^5;
sbit LED_LATCH = P0^6; /* 跑马灯 U15 锁存 */
sbit LED_CLOCK = P0^7; /* 跑马灯 U15 移位时钟 */
sbit SEG_SER = P2^1; /* 数码管 U22 串行数据 */
sbit SEG_LATCH = P2^2; /* 数码管 U22 锁存 */
sbit SEG_CLOCK = P2^3;
void board_init(void);
void board_led_write(unsigned char lit_mask);

#endif
