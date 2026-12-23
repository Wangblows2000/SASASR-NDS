#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 SOCLi_ReadFrom(void *s, void *buf, s32 len, u16 *port, u32 *addr, s32 flags);

#pragma thumb on

s32 SOC_RecvFrom(void *s, void *buf, s32 len, s32 flags, void *sa) {
    u32 addr;
    u16 port;
    s32 r = SOCLi_ReadFrom(s, buf, len, &port, &addr, flags);

    if (r >= 0 && sa) {
        UnkStruct_SockAddr *p = sa;
        p->port = W40_SWAP16(port);
        p->addr = W40_SWAP32(addr);
    }
    return r;
}

#pragma thumb reset
