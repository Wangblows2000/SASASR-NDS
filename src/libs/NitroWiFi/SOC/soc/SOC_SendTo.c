#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 SOCL_WriteTo(void *s, const void *buf, s32 len, u16 port, u32 addr, s32 flags);

#pragma thumb on

s32 SOC_SendTo(void *s, const void *buf, s32 len, s32 flags, const UnkStruct_SockAddr *sa) {
    u16 port;
    u32 addr;

    if (sa != NULL) {
        port = W40_SWAP16(sa->port);
        addr = W40_SWAP32(sa->addr);
    } else {
        port = 0;
        addr = 0;
    }
    return SOCL_WriteTo(s, buf, len, port, addr, flags);
}

#pragma thumb reset
