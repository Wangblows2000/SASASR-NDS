#include <nitro/types.h>
#include <w24/buf.h>

#pragma thumb on

typedef void *(*AllocFn)(u32 a, u32 size);
typedef void (*FreeFn)(u32 a, void *p, u32 c);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

BOOL DWCi_Http_GrowBuffer(u8 *o, W24Buf *b, s32 n) {
    AllocFn alloc = *(AllocFn *)(o + 0x1010);
    FreeFn fr = *(FreeFn *)(o + 0x1014);
    char *nb;
    if (n <= 0) {
        return FALSE;
    }
    nb = alloc(0, b->fc + n);
    if (nb == NULL) {
        return FALSE;
    }
    MI_CpuCopy8(b->base, nb, b->fc);
    fr(0, b->base, 0);
    if (nb == NULL) {
        return FALSE;
    }
    b->cur += nb - b->base;
    b->base = nb;
    b->fc += n;
    b->end = nb + b->fc;
    return TRUE;
}

#pragma thumb reset
