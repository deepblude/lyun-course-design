/* External RAM: 0x7000..0x70FF, inclusive, 256 bytes. */
volatile unsigned char xdata external_ram[256] _at_ 0x7000;
void main(void)
{
    unsigned int i;
    for (i = 0; i < 256; i++)
        external_ram[i] = 0xFF;
    while (1);
}
