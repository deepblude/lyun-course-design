#include "board.h"

void board_init(void)
{
    unsigned char i;
    EA = 0;
    BUZZER = 0;
    RELAY = 1;
	//1-4都不管电机相关
    P01 = 1; 
    P02 = 1; 
    P03 = 1;
    P04 = 1;
    BOARD_LED = 1;
    P2 |= 0xF0;
    P1M1 |= 0x04;
    P1M0 &= ~0x04;
    P4M1 &= ~0x01;
    P4M0 |= 0x01;
    P5M1 &= ~0x20;
    P5M0 |= 0x20;
    /* Release key inputs; leave unrelated P3 bits and UART pins untouched. */
    /* 0x1C 仅选择 P3.2/P3.3/P3.4，准双向口写 1 后读取按键。 */
    P3 |= 0x1C;
    P3M1 &= ~0x1C;
    P3M0 &= ~0x1C;
    /* P2.0 belongs to OLED. Only set display pins to push-pull. */
    P2M1 &= ~0xFE;
    P2M0 |= 0xFE;
    SEG_SER = 1;
    SEG_CLOCK = 0;
    SEG_LATCH = 0;
    P0M1 &= ~0xE0;
    P0M0 |= 0xE0; /* 只配置 U15 的三根控制线，保留电机位 */
    LED_LATCH = 0;
    LED_SER = 1;
    for (i = 0; i < 8; ++i) {
        LED_CLOCK = 0;
        LED_CLOCK = 1;
    }
    LED_LATCH = 1;
    LED_LATCH = 0;
}

/* 逻辑 1 表示亮，板上低有效，因此发送前取反；不整口覆盖 P0。 */
void board_led_write(unsigned char lit_mask)
{
    unsigned char i, value;
    /* 灯效传入“1=亮”，硬件“0=亮”，只在驱动边界反相一次。 */
    value = ~lit_mask;
    LED_LATCH = 0;
    for (i = 0; i < 8; ++i) {
        LED_CLOCK = 0;
        LED_SER = (value & 0x80) != 0;
        LED_CLOCK = 1;
        value <<= 1;
    }
    LED_LATCH = 1;
    LED_LATCH = 0;
}
