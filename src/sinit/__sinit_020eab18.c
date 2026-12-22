#include <nitro/types.h>

s32 func_0203b000(void *self, const char *s); /* hash of s */

extern s32 data_021041d0[];
extern s32 data_021041d8[];
extern s32 data_021041dc[];
extern s32 data_021041e0[];
extern s32 data_021041e4[];
extern s32 data_021041e8[];
extern s32 data_021041ec[];
extern s32 data_021041f0[];
extern s32 data_021041f4[];
extern s32 data_021041f8[];
extern s32 data_021041fc[];
extern s32 data_02104200[];
extern s32 data_02104204[];
extern s32 data_02104208[];
extern s32 data_0210420c[];
extern s32 data_02104210[];
extern s32 data_02104214[];

extern const char data_021042cc[];
extern const char data_021042dc[];
extern const char data_021042e4[];
extern const char data_021042ec[];
extern const char data_021042f4[];
extern const char data_021042fc[];
extern const char data_02104304[];
extern const char data_0210430c[];
extern const char data_02104314[];
extern const char data_02104318[];
extern const char data_02104324[];
extern const char data_02104328[];
extern const char data_0210432c[];
extern const char data_02104330[];
extern const char data_02104334[];
extern const char data_02104338[];

#pragma opt_propagation off

/* Static initialiser written as a plain function: its .ctor entry stays in the gap object. */
#pragma define_section init ".init" abs32 RX
#pragma section init begin
#pragma thumb on
void __sinit_020eab18(void)
{
    const char *s;

    s = data_021042cc;
    data_021041d0[17] = func_0203b000(data_02104214, s);
    s = data_021042dc;
    data_021041d0[16] = func_0203b000(data_02104210, s);
    s = data_021042e4;
    data_021041d0[15] = func_0203b000(data_0210420c, s);
    s = data_021042ec;
    data_021041d0[14] = func_0203b000(data_02104208, s);
    s = data_021042f4;
    data_021041d0[13] = func_0203b000(data_02104204, s);
    s = data_021042fc;
    data_021041d0[12] = func_0203b000(data_02104200, s);
    s = data_02104304;
    data_021041d0[11] = func_0203b000(data_021041fc, s);
    s = data_0210430c;
    data_021041d0[10] = func_0203b000(data_021041f8, s);
    s = data_02104314;
    data_021041d0[9] = func_0203b000(data_021041f4, s);
    s = data_02104318;
    data_021041d0[8] = func_0203b000(data_021041f0, s);
    s = data_02104324;
    data_021041d0[7] = func_0203b000(data_021041ec, s);
    s = data_02104328;
    data_021041d0[6] = func_0203b000(data_021041e8, s);
    s = data_0210432c;
    data_021041d0[5] = func_0203b000(data_021041e4, s);
    s = data_02104330;
    data_021041d0[4] = func_0203b000(data_021041e0, s);
    s = data_02104334;
    data_021041d0[3] = func_0203b000(data_021041dc, s);
    s = data_02104338;
    data_021041d0[2] = func_0203b000(data_021041d8, s);
}
#pragma thumb reset
#pragma section init end
