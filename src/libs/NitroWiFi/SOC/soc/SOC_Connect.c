#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 SOCL_Connect(void *s, u16 port, u32 addr);

#pragma thumb on

s32 SOC_Connect(void *s, const UnkStruct_SockAddr *sa) {
    return SOCL_Connect(s, W40_SWAP16(sa->port), W40_SWAP32(sa->addr));
}

#pragma thumb reset
