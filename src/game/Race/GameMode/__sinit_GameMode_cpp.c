#include <nitro/types.h>

extern s32 data_02104fa8[];
extern s32 sCrashPenalty;
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_GameMode_cpp(void)
{
    data_02104fa8[3] = 0x3244; /* pi */
    data_02104fa8[4] = FX_Div(FX_Mul(data_02104fa8[3], data_02104fa8[0]), data_02104fa8[5]);
    sCrashPenalty = 0xa000;
}
#pragma thumb reset
#pragma section init end
