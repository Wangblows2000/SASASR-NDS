#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b4d54;

typedef struct UnkStruct_020b4d54 {
    s32 f0;
    u8 pad4[0x484];
    void (*cb)(struct UnkStruct_020b4d54 *, s32, s32, void *);
    u8 pad48c[8];
    void *cbArg;
    u8 pad498[0x21c];
    s32 sock;
    u32 f6b8;
} UnkStruct_020b4d54;

extern s32 data_02121b70;

BOOL func_0209bfb0(s32 sock);
s32 func_0209bda4(s32 sock, void *buf, s32 len, s32 flags, UnkAddr_020b4d54 *from, s32 *fromlen);
s32 func_020b36a0(UnkStruct_020b4d54 *c, u32 addr, u16 port);
void *func_020b2ddc(UnkStruct_020b4d54 *c, u32 addr, u16 port);
BOOL func_020b2e58(void *r);
void func_020b2e40(void *r, s32 x);
void func_020b3640(UnkStruct_020b4d54 *c, void *r);
u32 func_0209c198(void);
void func_0209bd10(s32 sock);

s32 func_020b4d54(UnkStruct_020b4d54 *c) {
    u8 buf[1500];
    UnkAddr_020b4d54 from;
    s32 fromlen = 8;
    void *r;

    while (func_0209bfb0(c->sock)) {
        if (func_0209bda4(c->sock, buf, 1499, 0, &from, &fromlen) == -1) {
            continue;
        }
        if (func_020b36a0(c, from.addr, from.port) != -1) {
            continue;
        }
        r = func_020b2ddc(c, from.addr, from.port);
        if (func_020b2e58(r)) {
            return 5;
        }
        func_020b2e40(r, 0x11);
        func_020b3640(c, r);
    }
    if (func_0209c198() - c->f6b8 > 2000) {
        func_0209bd10(c->sock);
        c->sock = -1;
        c->f0 = 1;
        c->cb(c, 3, data_02121b70, c->cbArg);
    }
    return 0;
}

#pragma thumb reset
