#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020ae3f0;

typedef struct {
    s32 sock;
} UnkStruct_020ae3f0;

BOOL func_0209bfb0(s32 sock);
s32 func_0209bda4(s32 sock, void *buf, s32 len, s32 flags, UnkAddr_020ae3f0 *from, s32 *fromlen);
s32 func_0209be4c(s32 sock);
BOOL func_020ae304(UnkStruct_020ae3f0 *o, u32 addr, u16 port);
BOOL func_020ae394(UnkStruct_020ae3f0 *o, u32 addr, u16 port, s32 x);
void func_020af16c(UnkStruct_020ae3f0 *o);
BOOL func_020ae138(UnkStruct_020ae3f0 *o, u8 *buf, s32 len, u32 addr, u16 port);

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

BOOL func_020ae3f0(UnkStruct_020ae3f0 *o) {
    u8 buf[1500];
    UnkAddr_020ae3f0 from;
    s32 fromlen;
    s32 r;
    s32 e;

    while (func_0209bfb0(o->sock)) {
        fromlen = 8;
        r = func_0209bda4(o->sock, buf, 1500, 0, &from, &fromlen);
        if (r == -1) {
            e = func_0209be4c(o->sock);
            if (e == -15) {
                if (!func_020ae304(o, from.addr, NTOHS(from.port))) {
                    return FALSE;
                }
            } else if (e == -23) {
                if (!func_020ae394(o, from.addr, NTOHS(from.port), 0)) {
                    return FALSE;
                }
            } else if (e != -35) {
                func_020af16c(o);
                return FALSE;
            }
        } else {
            if (!func_020ae138(o, buf, r, from.addr, NTOHS(from.port))) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
