#include <nitro/types.h>

#pragma thumb on

void func_0209c8f0(u8 *buf, u32 n);
void *func_020e1294(void *dst, const void *src, u32 n);
BOOL func_0209d880(void *bn, const u8 *buf, u32 len);
BOOL func_0209d2f0(void *r, const void *e, const void *m, const void *a);
BOOL func_0209d8ac(void *bn, u8 *out);

s32 func_0209c924(u8 *key, const u8 *msg, u32 len, u8 *out) {
    u8 block[0x80];
    u8 bn[0x104];
    u8 *p = block;
    u32 pad;
    if (len > 0x75) {
        return -1;
    }
    p[0] = 0;
    p[1] = 2;
    pad = 0x7d - len;
    func_0209c8f0(p + 2, pad);
    p[2 + pad] = 0;
    func_020e1294(p + 2 + (0x7e - len), msg, len);
    if (!func_0209d880(bn, p, 0x80) || !func_0209d2f0(bn, key + 0x104, key, bn) || !func_0209d8ac(bn, out)) {
        return -1;
    }
    return 0;
}

#pragma thumb reset
