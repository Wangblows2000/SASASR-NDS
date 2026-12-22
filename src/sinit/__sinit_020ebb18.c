#include <nitro/types.h>

extern s32 data_02115174[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebb18(void)
{
    data_02115174[0] = 0x1800;
    data_02115174[1] = 0x1800;
    data_02115174[2] = 0x2333;
    data_02115174[3] = 0x1800;
    data_02115174[4] = 0x2000;
    data_02115174[5] = 0x1b33;
    data_02115174[6] = 0x1800;
    data_02115174[7] = 0x1800;
    data_02115174[8] = 0x1800;
    data_02115174[9] = 0x1000;
    data_02115174[10] = 0x1000;
    data_02115174[11] = 0x1000;
    data_02115174[12] = 0x1b33;
    data_02115174[13] = 0x1800;
    data_02115174[14] = 0x1800;
    data_02115174[15] = 0x1800;
    data_02115174[16] = 0x1800;
    data_02115174[17] = 0x1800;
    data_02115174[18] = 0x1800;
    data_02115174[19] = 0x1000;
}
#pragma thumb reset
#pragma section init end
