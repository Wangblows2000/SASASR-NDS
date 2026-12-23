#include <nitro/types.h>
#include <w24/mod.h>

#pragma thumb on

void MI_CpuFill8(void *p, u32 v, u32 n);
void MI_CpuCopy8(void *src, void *dst, u32 n);

void DWC_Auth_GetResult(s32 *out) {
    if (W24_CTX == 0) {
        MI_CpuFill8(out, 0, 0x1c4);
    }
    MI_CpuCopy8(W24_CTX + 0x1008, out, 0x1c4);
    if (out[0] < 20000 || out[0] >= 30000) {
        out[0] = 20998;
    }
    if (out[0] >= 20100) {
        out[0] = -out[0];
    }
}

#pragma thumb reset
