#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_0209c6b0;

typedef struct {
    u8 pad0[0xc];
    u32 **addrList;
} UnkHostEnt_0209c6b0;

u32 func_0209be34(const char *s);
UnkHostEnt_0209c6b0 *func_020b8b48(const char *s);

BOOL func_0209c6b0(const char *host, s32 port0, UnkStruct_0209c6b0 *sa) {
    UnkHostEnt_0209c6b0 *he;
    u16 port = port0;
    sa->family = 2;
    sa->port = (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00));
    sa->addr = func_0209be34(host);
    if (sa->addr == (u32)-1) {
        he = func_020b8b48(host);
        if (he == 0) {
            return FALSE;
        }
        sa->addr = **he->addrList;
    }
    return TRUE;
}

#pragma thumb reset
