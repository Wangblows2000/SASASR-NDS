#include <nitro/types.h>

s32 func_0203b000(void *self, const char *s); /* hash of s */
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */

extern s32 data_02106ea8[];
extern s32 data_02106eb8[];
extern s32 data_02106ebc[];

extern const char data_02106fbc[];
extern const char data_02107048[];

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020eb490(void)
{
    const char *s;

    data_02106ea8[9] = 0x3244;
    data_02106ea8[6] = func_020cd8e8(func_020ce1a4(0x3244, data_02106ea8[8]), data_02106ea8[7]);
    s = data_02107048;
    data_02106ea8[5] = func_0203b000(data_02106ebc, s);
    s = data_02106fbc;
    data_02106ea8[4] = func_0203b000(data_02106eb8, s);
}
#pragma thumb reset
#pragma section init end
