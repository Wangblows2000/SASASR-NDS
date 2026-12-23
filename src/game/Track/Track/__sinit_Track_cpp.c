#include <nitro/types.h>

s32 NameHash_FromString(void *self, const char *s); /* hash of s */
fx32 FX_Mul(fx32 a, fx32 b); /* multiply */
fx32 FX_Div(fx32 a, fx32 b); /* divide */

extern s32 data_02106ea8[];
extern s32 sTrackCommonPackageKey[];
extern s32 sTrackPackageKey[];

extern const char data_02106fbc[];
extern const char data_02107048[];

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_Track_cpp(void)
{
    const char *s;

    data_02106ea8[9] = 0x3244;
    data_02106ea8[6] = FX_Div(FX_Mul(0x3244, data_02106ea8[8]), data_02106ea8[7]);
    s = data_02107048;
    data_02106ea8[5] = NameHash_FromString(sTrackPackageKey, s);
    s = data_02106fbc;
    data_02106ea8[4] = NameHash_FromString(sTrackCommonPackageKey, s);
}
#pragma thumb reset
#pragma section init end
