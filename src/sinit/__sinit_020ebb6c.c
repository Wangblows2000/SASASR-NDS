#include <nitro/types.h>

extern s32 data_0211546c;

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebb6c(void)
{
    data_0211546c = 0;
}
#pragma thumb reset
#pragma section init end
