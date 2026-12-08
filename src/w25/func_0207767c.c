// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u8 f4[1];
} UnkStruct_0207767c;

extern u8 data_0211ead4[];

void func_02077790(const void *src, void *dst, s32 len, void *x, void *y, const void *key, u32 keylen);

void func_0207767c(s32 mode, UnkStruct_0207767c *out, const void *src, s16 *lenp, u16 *flag, void *x) {
    if (mode == 1) {
        *flag = 1;
        func_02077790(src, out->f4, *lenp, x, &out->f2, data_0211ead4, 8);
        out->f0 = func_02077ca0(*lenp);
        *lenp = *lenp + 4;
    } else {
        func_02077bc4(out, src, *lenp);
    }
}

#pragma thumb reset
