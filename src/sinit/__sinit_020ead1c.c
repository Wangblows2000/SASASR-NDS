#include <nitro/types.h>

extern s32 data_0210495c[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ead1c(void)
{
    data_0210495c[0] = 0x1400;
    data_0210495c[1] = 0x666;
    data_0210495c[2] = 0xccd;
    data_0210495c[3] = 0x4cd;
    data_0210495c[4] = 0x2000;
    data_0210495c[8] = 0x1400;
    data_0210495c[9] = 0x666;
    data_0210495c[10] = 0xccd;
    data_0210495c[11] = 0x400;
    data_0210495c[12] = 0x2000;
    data_0210495c[16] = 0x1400;
    data_0210495c[17] = 0x666;
    data_0210495c[18] = 0xccd;
    data_0210495c[19] = 0x333;
    data_0210495c[20] = 0x2000;
}
#pragma thumb reset
#pragma section init end
