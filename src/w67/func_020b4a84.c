#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[2];
} UnkB2_020b4a84;

typedef struct {
    u8 pad0[0x7c];
    u8 *buf;
    s32 len;
    u8 pad84[0x630];
    s32 sock;
} UnkStruct_020b4a84;

s32 func_020b46dc(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 func_020b49e8(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 func_0209bdc8(s32 sock, u8 *buf, s32 len, s32 flags);
s32 func_020b4994(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 func_020b489c(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
s32 func_020b4764(UnkStruct_020b4a84 *c, u8 *buf, s32 len);
void func_020e12ac(void *dst, const void *src, u32 n);
void func_020b3944(UnkStruct_020b4a84 *c);

s32 func_020b4a84(UnkStruct_020b4a84 *c) {
    u16 len;
    s32 ret = 0;
    u8 *p;

    if (c->len < 3) {
        goto done;
    }
    do {
        p = c->buf;
        {
            u8 *d = (u8 *)&len;
            d[0] = p[0];
            d[1] = p[1];
        }
        len = (u16)(((len >> 8) & 0xff) | ((len << 8) & 0xff00));
        if (len > 0x1000) {
            ret = 4;
            goto done;
        }
        if (c->len < len) {
            return 0;
        }
        switch ((s8)p[2]) {
        case 0:
            break;
        case 1:
            ret = func_020b46dc(c, p + 3, len - 3);
            break;
        case 2:
            ret = func_020b49e8(c, p + 3, len - 3);
            break;
        case 3:
            if (func_0209bdc8(c->sock, p, len, 0) <= 0) {
                return 3;
            }
            break;
        case 4:
            ret = func_020b4994(c, p + 3, len - 3);
            break;
        case 5:
            ret = func_020b489c(c, p + 3, len - 3);
            break;
        case 6:
            ret = func_020b4764(c, p + 3, len - 3);
            break;
        }
        if ((c->len -= len) != 0 && c->buf != NULL) {
            func_020e12ac(c->buf, c->buf + len, c->len);
        }
    } while (ret == 0 && c->len >= 3);
done:
    if (ret != 0) {
        func_020b3944(c);
    }
    return ret;
}

#pragma thumb reset
