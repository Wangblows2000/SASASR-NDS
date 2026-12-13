#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[4];
} UnkB4_020b4764;

typedef struct {
    u8 b[2];
} UnkB2_020b4764;

typedef struct UnkStruct_020b4764 {
    u8 pad0[0x490];
    void (*cb)(struct UnkStruct_020b4764 *, char *, u32, u16, u32, u8 *, void *);
    void *cbArg;
} UnkStruct_020b4764;

s32 func_020b3860(u8 *buf, s32 len);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

s32 func_020b4764(UnkStruct_020b4764 *c, u8 *buf, s32 len) {
    u32 a;
    u32 v;
    u16 b;
    s32 n2;
    u8 more;
    char *name;
    s32 i;
    s32 count;
    s32 n;
    u8 *d;

    if (len < 2) {
        return 4;
    }
    more = buf[0];
    count = buf[1];
    buf += 2;
    len -= 2;
    for (i = 0; i < count; i++) {
        name = (char *)buf;
        n = func_020b3860(buf, len);
        if (n == -1) {
            return 4;
        }
        len -= n;
        buf += n;
        if (len < 11) {
            return 4;
        }
        len -= 10;
        d = (u8 *)&a; d[0] = buf[0]; d[1] = buf[1]; d[2] = buf[2]; d[3] = buf[3];
        d = (u8 *)&b; d[0] = buf[4]; d[1] = buf[5];
        d = (u8 *)&v; d[0] = buf[6]; d[1] = buf[7]; d[2] = buf[8]; d[3] = buf[9];
        buf += 10;
        v = HTONL(v);
        n2 = func_020b3860(buf, len);
        if (n2 == -1) {
            return 4;
        }
        c->cb(c, name, a, b, v, buf, c->cbArg);
        buf += n2;
        len -= n2;
    }
    if (more) {
        c->cb(c, NULL, 0, 0, 0, NULL, c->cbArg);
    }
    return 0;
}

#pragma thumb reset
