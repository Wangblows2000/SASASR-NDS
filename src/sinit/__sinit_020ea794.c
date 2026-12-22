#include <nitro/types.h>

extern s32 data_02114610[];

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ea794(void)
{
    data_02114610[1] = 0;
    data_02114610[2] = 0;
}
#pragma thumb reset
#pragma section init end
