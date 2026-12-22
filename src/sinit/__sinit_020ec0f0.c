#include <nitro/types.h>

extern s32 data_0210a51c[];
extern const char data_0210a6a4[];
extern const char data_0210a6b0[];
extern const char data_0210a6bc[];
extern const char data_0210a6c4[];
extern const char data_0210a6d4[];
fx32 func_020ce1a4(fx32 a, fx32 b); /* multiply */
fx32 func_020cd8e8(fx32 a, fx32 b); /* divide */
s32 func_0205603c(const char *s); /* hash of s */

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020ec0f0(void)
{
    data_0210a51c[1] = 0x3244; /* pi */
    data_0210a51c[7] = func_020cd8e8(func_020ce1a4(data_0210a51c[1], data_0210a51c[0]), data_0210a51c[8]);
    data_0210a51c[6] = func_0205603c(data_0210a6a4);
    data_0210a51c[5] = func_0205603c(data_0210a6b0);
    data_0210a51c[4] = func_0205603c(data_0210a6bc);
    data_0210a51c[3] = func_0205603c(data_0210a6c4);
    data_0210a51c[2] = func_0205603c(data_0210a6d4);
}
#pragma thumb reset
#pragma section init end
