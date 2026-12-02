#include <REGX52.H>
#include <INTRINS.H>
#ifndef STEP_MS
#define STEP_MS 500
#endif
#ifndef PATTERN
#define PATTERN 0
#endif
/* AT89C52, 12 MHz, classic 12T core. Active-low LEDs on P1. */
/* Software delay: nominal 10 ms; inspect generated code for calibration. */
void Delay10ms(void)
{
    unsigned char i, j;
    /* 12 NOPs compensate loop overhead for this C51 build. */
    _nop_(); _nop_(); _nop_(); _nop_();
    _nop_(); _nop_(); _nop_(); _nop_();
    _nop_(); _nop_(); _nop_(); _nop_();
    i = 20;
    do {
        j = 248;
        while (--j);
    } while (--i);
}
void DelayStep(void)
{
    unsigned char n;
    for (n = 0; n < STEP_MS / 10; ++n) Delay10ms();
}
void main(void)
{
    unsigned char index = 0;
    bit forward = 1;
    P1 = 0xFF;
    while (1) {
#if PATTERN == 1
        P1 = (index & 1) ? 0xAA : 0x55;
#else
        if (forward) P1 = ~(0x01 << index);
        else P1 = ~(0x80 >> index);
        if (index == 7) forward = !forward;
#endif
        index = (index + 1) % 8;
        DelayStep();
    }
}

