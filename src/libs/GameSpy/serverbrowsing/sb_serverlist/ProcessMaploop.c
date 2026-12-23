#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[4];
} UnkB4_020b489c;

typedef struct {
    u8 b[2];
} UnkB2_020b489c;

typedef struct UnkStruct_020b489c {
    u8 pad0[0x48c];
    void (*cb)(struct UnkStruct_020b489c *, void *, u32, s32, char **, void *);
    u8 pad490[4];
    void *cbArg;
} UnkStruct_020b489c;

s32 SBServerListFindServerByIP(UnkStruct_020b489c *c, u32 a, u16 b);
void *SBServerListNth(UnkStruct_020b489c *c, s32 n);
s32 NTSLengthSB(u8 *buf, s32 len);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

s32 ProcessMaploop(UnkStruct_020b489c *c, u8 *buf, s32 len) {
    char *fields[16];
    u32 v;
    u32 a;
    u16 b;
    u32 key;
    void *r;
    s32 nf;
    s32 i;
    s32 n;
    void (*cb)(struct UnkStruct_020b489c *, void *, u32, s32, char **, void *);

    if (len < 11) {
        return 4;
    }
    {
        u8 *d = (u8 *)&a;
        d[0] = buf[0];
        d[1] = buf[1];
        d[2] = buf[2];
        d[3] = buf[3];
    }
    {
        u8 *d = (u8 *)&b;
        d[0] = buf[4];
        d[1] = buf[5];
    }
    n = SBServerListFindServerByIP(c, a, b);
    if (n == -1) {
        return 0;
    }
    r = SBServerListNth(c, n);
    {
        u8 *d = (u8 *)&v;
        d[0] = buf[6];
        d[1] = buf[7];
        d[2] = buf[8];
        d[3] = buf[9];
    }
    key = HTONL(v);
    nf = buf[10];
    len -= 11;
    buf += 11;
    for (i = 0; i < nf && i < 16; i++) {
        if (len < 1) {
            break;
        }
        n = NTSLengthSB(buf, len);
        if (n == -1) {
            return 4;
        }
        fields[i] = (char *)buf;
        buf += n;
        len -= n;
    }
    cb = c->cb;
    if (cb == NULL) {
        return 0;
    }
    cb(c, r, key, i, fields, c->cbArg);
    return 0;
}

#pragma thumb reset
