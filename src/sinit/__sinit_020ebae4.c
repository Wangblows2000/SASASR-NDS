#include <nitro/types.h>

extern s32 data_02107b54[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebae4(void)
{
    data_02107b54[12] = 0;
    data_02107b54[13] = 0;
    data_02107b54[14] = 0;
    data_02107b54[9] = 0x1000;
    data_02107b54[10] = 0;
    data_02107b54[11] = 0;
    data_02107b54[6] = 0;
    data_02107b54[7] = 0x1000;
    data_02107b54[8] = 0;
    data_02107b54[3] = 0;
    data_02107b54[4] = 0;
    data_02107b54[5] = 0x1000;
    data_02107b54[0] = 0x1000;
    data_02107b54[1] = 0x1000;
    data_02107b54[2] = 0x1000;
    data_02107b54[15] = 0x800;
    data_02107b54[16] = 0x800;
    data_02107b54[17] = 0x800;
}
#pragma thumb reset
#pragma section init end
