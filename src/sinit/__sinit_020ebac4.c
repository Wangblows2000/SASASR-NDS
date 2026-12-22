#include <nitro/types.h>

extern s32 data_02107b24[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebac4(void)
{
    data_02107b24[4] = 0;
    data_02107b24[5] = 0;
    data_02107b24[6] = 0;
    data_02107b24[7] = 0x1000;
    data_02107b24[8] = 0;
    data_02107b24[9] = 0;
    data_02107b24[10] = 0;
    data_02107b24[11] = 0;
}
#pragma thumb reset
#pragma section init end
