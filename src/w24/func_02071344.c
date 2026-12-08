#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

void func_020d5174(void *p, u32 v, u32 n);
void func_020d5208(void *src, void *dst, u32 n);

void func_02071344(s32 *out) {
    if (W24_CTX == 0) {
        func_020d5174(out, 0, 0x1c4);
    }
    func_020d5208(W24_CTX + 0x1008, out, 0x1c4);
    if (out[0] < 20000 || out[0] >= 30000) {
        out[0] = 20998;
    }
    if (out[0] >= 20100) {
        out[0] = -out[0];
    }
}

#pragma thumb reset
