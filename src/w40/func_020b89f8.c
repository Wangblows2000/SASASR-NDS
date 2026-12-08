#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

s32 func_020b73dc(void *s, u16 port);

#pragma thumb on

s32 func_020b89f8(void *s, const UnkStruct_SockAddr *sa) {
    return func_020b73dc(s, W40_SWAP16(sa->port));
}

#pragma thumb reset
