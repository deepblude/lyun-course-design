#ifndef PROJECT_DISPLAY_H
#define PROJECT_DISPLAY_H

#define SEG_BLANK 0xFF
#define SEG_DASH 0xBF
unsigned char display_digit(unsigned char digit);
void display_scan(void); /* ISR：每次只扫一位 */
void display_publish(unsigned char *frame); /* 主循环：发布完整四位帧 */

#endif
