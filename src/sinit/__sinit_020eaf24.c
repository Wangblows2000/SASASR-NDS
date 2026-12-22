#include <nitro/types.h>

extern s32 data_02104fa8[];
extern s32 data_02114d80;
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020eaf24(void)
{
    data_02104fa8[3] = 0x3244; /* pi */
    data_02104fa8[4] = func_020cd8e8(func_020ce1a4(data_02104fa8[3], data_02104fa8[0]), data_02104fa8[5]);
    data_02114d80 = 0xa000;
}
#pragma thumb reset
#pragma section init end
