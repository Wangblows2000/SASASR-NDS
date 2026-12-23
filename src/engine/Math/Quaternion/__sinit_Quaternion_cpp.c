#include <nitro/types.h>

extern s32 sQuatConstants[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Quaternion_cpp(void)
{
    sQuatConstants[4] = 0;
    sQuatConstants[5] = 0;
    sQuatConstants[6] = 0;
    sQuatConstants[7] = 0x1000;
    sQuatConstants[8] = 0;
    sQuatConstants[9] = 0;
    sQuatConstants[10] = 0;
    sQuatConstants[11] = 0;
}
#pragma thumb reset
#pragma section init end
