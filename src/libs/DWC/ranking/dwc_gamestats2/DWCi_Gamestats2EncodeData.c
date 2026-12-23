#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

void *DWC_Alloc(u32 heap, u32 size);
void DWC_Free(u32 heap, void *p, u32 a);
void DWCi_Gamestats2SeedRand(u32 seed);
u8 DWCi_Gamestats2GetRandByte(void);
void B64Encode(u8 *src, char *dst, s32 n, u32 mode);
s32 DWCi_Gamestats2GetEncodedLength(s32 n);

s32 DWCi_Gamestats2EncodeData(char *out, u8 *a, s32 alen, u8 *b, u32 blen) {
    u32 sum = 0;
    s32 total = blen + alen;
    u8 *p;
    s32 i;
    u32 v;

    p = DWC_Alloc(8, total + 4);
    if (p == 0) {
        return 2;
    }
    for (i = 0; i < alen; i++) {
        p[i + 4] = a[i];
    }
    for (i = 0; i < (s32)blen; i++) {
        (p + alen)[i + 4] = b[i];
    }
    for (i = 0; i < total; i++) {
        sum += p[i + 4];
    }
    DWCi_Gamestats2SeedRand(sum);
    for (i = 0; i < total; i++) {
        p[i + 4] ^= DWCi_Gamestats2GetRandByte();
    }
    v = sum ^ sWork_dwc_gamestats2.unk50;
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
    B64Encode(p, out, total + 4, 2);
    DWC_Free(8, p, 0);
    out[DWCi_Gamestats2GetEncodedLength(total + 4)] = 0;
    return 0;
}

#pragma thumb reset
