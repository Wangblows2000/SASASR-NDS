#include <nitro/types.h>

extern s32 sSounderGroupStatics[];
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */
s32 Audio_HashString(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_iSAL2_SounderGroup_cpp(void)
{
    sSounderGroupStatics[0] = 0x3244; /* pi */
    sSounderGroupStatics[12] = FX_Div(FX_Mul(sSounderGroupStatics[0], sSounderGroupStatics[14]), sSounderGroupStatics[13]);
    sSounderGroupStatics[6] = Audio_HashString((const char *)sSounderGroupStatics[7]);
}
#pragma thumb reset
#pragma section init end
