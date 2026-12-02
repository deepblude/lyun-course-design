/* 0x7000..0x7030 -> 0x30..0x60, inclusive, 49 bytes. */
volatile unsigned char xdata external_ram[49] _at_ 0x7000;
volatile unsigned char data internal_ram[49] _at_ 0x30;
void main(void)
{
    unsigned char i;
    for (i = 0; i < 49; i++)
        external_ram[i] = i;
    for (i = 0; i < 49; i++)
        internal_ram[i] = external_ram[i];
    while (1);
}
