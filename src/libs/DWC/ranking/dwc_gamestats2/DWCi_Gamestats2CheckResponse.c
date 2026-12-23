#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

extern UnkHex_0208e52c data_020fdef4;
extern UnkStr20_0208e52c data_0210ea14;

s32 DWCi_Gamestats2GetEncodedLength(s32 n);
void *DWC_Alloc(u32 heap, u32 size);
void DWC_Free(u32 heap, void *p, u32 a);
void B64Encode(u8 *src, u8 *dst, s32 n, u32 mode);
void MATH_CalcSHA1(u8 *out, void *data, u32 len);
s32 strncmp(const void *a, const void *b, u32 n);

BOOL DWCi_Gamestats2CheckResponse(u8 *buf, s32 len) {
    char hexout[41];
    u8 digest[20];
    UnkHex_0208e52c hex = data_020fdef4;
    s32 n;
    u8 *p;
    u8 *q;
    s32 o;
    s32 i;

    if (len <= 40) {
        return FALSE;
    }
    n = len - 40;
    p = DWC_Alloc(8, DWCi_Gamestats2GetEncodedLength(n) + 0x29);
    if (p == 0) {
        return FALSE;
    }
    *(UnkStr20_0208e52c *)p = data_0210ea14;
    B64Encode(buf, p + 0x14, n, 2);
    o = DWCi_Gamestats2GetEncodedLength(n);
    q = p + 0x14;
    q += o;
    *(UnkStr20_0208e52c *)q = data_0210ea14;
    MATH_CalcSHA1(digest, p, DWCi_Gamestats2GetEncodedLength(n) + 0x28);
    DWC_Free(8, p, 0);
    for (i = 0; i < 20; i++) {
        hexout[i * 2] = hex.s[digest[i] >> 4];
        hexout[i * 2 + 1] = hex.s[digest[i] & 0xf];
    }
    hexout[40] = 0;
    len -= 40;
    if (strncmp(buf + len, hexout, 40) != 0) {
        return FALSE;
    }
    sWork_dwc_gamestats2.unk68 = buf;
    sWork_dwc_gamestats2.unk6c = n;
    return TRUE;
}

#pragma thumb reset
