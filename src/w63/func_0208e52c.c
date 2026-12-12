#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

extern UnkHex_0208e52c data_020fdef4;
extern UnkStr20_0208e52c data_0210ea14;

s32 func_0208e42c(s32 n);
void *func_020758c0(u32 heap, u32 size);
void func_020758ec(u32 heap, void *p, u32 a);
void func_0209c44c(u8 *src, u8 *dst, s32 n, u32 mode);
void func_020d09a4(u8 *out, void *data, u32 len);
s32 func_020e392c(const void *a, const void *b, u32 n);

BOOL func_0208e52c(u8 *buf, s32 len) {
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
    p = func_020758c0(8, func_0208e42c(n) + 0x29);
    if (p == 0) {
        return FALSE;
    }
    *(UnkStr20_0208e52c *)p = data_0210ea14;
    func_0209c44c(buf, p + 0x14, n, 2);
    o = func_0208e42c(n);
    q = p + 0x14;
    q += o;
    *(UnkStr20_0208e52c *)q = data_0210ea14;
    func_020d09a4(digest, p, func_0208e42c(n) + 0x28);
    func_020758ec(8, p, 0);
    for (i = 0; i < 20; i++) {
        hexout[i * 2] = hex.s[digest[i] >> 4];
        hexout[i * 2 + 1] = hex.s[digest[i] & 0xf];
    }
    hexout[40] = 0;
    len -= 40;
    if (func_020e392c(buf + len, hexout, 40) != 0) {
        return FALSE;
    }
    data_0210e9e4.unk68 = buf;
    data_0210e9e4.unk6c = n;
    return TRUE;
}

#pragma thumb reset
