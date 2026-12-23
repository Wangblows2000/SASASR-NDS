#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 SOCL_Bind(void *s, u16 port);

#pragma thumb on

s32 SOC_Bind(void *s, const UnkStruct_SockAddr *sa) {
    return SOCL_Bind(s, W40_SWAP16(sa->port));
}

#pragma thumb reset
