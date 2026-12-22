#include <nitro/types.h>

extern s32 data_02109308[];
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */
s32 func_0205603c(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ebe5c(void)
{
    data_02109308[7] = 0x3244; /* pi */
    data_02109308[10] = func_020cd8e8(func_020ce1a4(data_02109308[7], data_02109308[4]), data_02109308[8]);
    data_02109308[5] = func_0205603c((const char *)data_02109308[2]);
    data_02109308[3] = func_0205603c((const char *)data_02109308[1]);
    data_02109308[13] = func_0205603c((const char *)data_02109308[12]);
    data_02109308[11] = func_0205603c((const char *)data_02109308[6]);
}
#pragma thumb reset
#pragma section init end
