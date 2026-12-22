#include <nitro/types.h>

extern s32 data_0210961c[];
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */
s32 func_0205603c(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebebc(void)
{
    data_0210961c[0] = 0x3244; /* pi */
    data_0210961c[3] = func_020cd8e8(func_020ce1a4(data_0210961c[0], data_0210961c[5]), data_0210961c[4]);
    data_0210961c[2] = func_0205603c((const char *)data_0210961c[1]);
}
#pragma thumb reset
#pragma section init end
