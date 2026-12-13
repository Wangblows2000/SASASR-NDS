#include <nitro/types.h>

#pragma thumb on

static inline s32 Conv_02037ab0(u32 x) {
    s32 v = x << 1;
    if (v >= 0x1000) {
        v -= 0x2000;
    }
    if (v == 0xfff) {
        v++;
    }
    return v;
}

void func_02037ab0(s32 *out, const u16 *in) {
    s32 a = Conv_02037ab0(in[0] & 0xfff);
    s32 b = Conv_02037ab0(in[1] & 0xfff);
    s32 c = Conv_02037ab0(in[2] & 0xfff);
    s32 d = Conv_02037ab0((in[2] >> 12 & 0xf) | ((in[0] >> 4 & 0xf00) | (in[1] >> 8 & 0xf0)));
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}

#pragma thumb reset
