#include <nitro/types.h>

extern s32 sSounderStatics[];
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */
s32 Audio_HashString(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL2_Sounder_cpp(void)
{
    sSounderStatics[0] = 0x3244; /* pi */
    sSounderStatics[3] = FX_Div(FX_Mul(sSounderStatics[0], sSounderStatics[5]), sSounderStatics[4]);
    sSounderStatics[2] = Audio_HashString((const char *)sSounderStatics[1]);
}
#pragma thumb reset
#pragma section init end
