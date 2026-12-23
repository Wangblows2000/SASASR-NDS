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

u32 inet_addr(const char *s);
UnkHostEnt_0209c6b0 *SOC_GetHostByName(const char *s);

BOOL get_sockaddrin(const char *host, s32 port0, UnkStruct_0209c6b0 *sa) {
    UnkHostEnt_0209c6b0 *he;
    u16 port = port0;
    sa->family = 2;
    sa->port = (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00));
    sa->addr = inet_addr(host);
    if (sa->addr == (u32)-1) {
        he = SOC_GetHostByName(host);
        if (he == 0) {
            return FALSE;
        }
        sa->addr = **he->addrList;
    }
    return TRUE;
}

#pragma thumb reset
