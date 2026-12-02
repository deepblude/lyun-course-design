/* Student-ID suffix: decimal 43 = hexadecimal 0x2B. */
#define STUDENT_LAST_TWO 43
volatile unsigned char data internal_ram[80] _at_ 0x30;
void main(void)
{
    unsigned char i;
    for (i = 0; i < 80; i++)
        internal_ram[i] = STUDENT_LAST_TWO;
    while (1);
}
