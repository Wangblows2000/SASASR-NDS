#include <nitro/types.h>

#pragma thumb on

extern u8 data_021136c4[];

s32 func_020b3fbc(u8 flags);
BOOL func_020b4034(void *c, u8 *buf, s32 len);
BOOL func_020b3fe4(u8 *buf, s32 len);
s32 func_020e1324(const void *a, const void *b, u32 n);
void func_020b40b4(void *c, u8 *buf, s32 len, s32 *x, u16 *id);
void *func_020b2ddc(void *c, s32 x, u16 id);
BOOL func_020b2e58(void *r);
s32 func_020b40f8(void *c, void *r, u8 *buf, s32 len, s32 flag);
void func_020b3640(void *c, void *r);

s32 func_020b4300(void *c, u8 *buf, s32 len) {
    s32 x;
    u16 id;
    s32 hlen;
    u8 flags;
    void *r;
    s32 ret;

    if (len < 1) {
        return 0;
    }
    flags = buf[0];
    hlen = func_020b3fbc(flags);
    if (len < hlen) {
        return 0;
    }
    if ((flags & 0x40) && !func_020b4034(c, buf + hlen, len - hlen)) {
        return 0;
    }
    if ((flags & 0x80) && !func_020b3fe4(buf + hlen, len - hlen)) {
        return 0;
    }
    if (func_020e1324(buf + 1, data_021136c4, 4) == 0) {
        return -1;
    }
    func_020b40b4(c, buf, len, &x, &id);
    r = func_020b2ddc(c, x, id);
    if (func_020b2e58(r)) {
        return -2;
    }
    ret = func_020b40f8(c, r, buf, len, 1);
    func_020b3640(c, r);
    return ret;
}

#pragma thumb reset
