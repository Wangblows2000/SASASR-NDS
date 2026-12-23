#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkStruct_SockAddr;

typedef struct {
    u8 pad[0xb0];
    u16 port;
} UnkStruct_Sock;

u32 SOCL_GetHostID(void);

#pragma thumb on

static inline u16 HtoNs(u32 x) {
    return W40_SWAP16((u16)x);
}

s32 SOC_GetSockName(UnkStruct_Sock *s, UnkStruct_SockAddr *sa) {
    u32 ip;
    u16 port;

    if (s == NULL) {
        return -39;
    }
    ip = SOCL_GetHostID();
    port = s != NULL ? s->port : 0;
    if (ip == 0) {
        port = 0;
    }
    sa->len = 8;
    sa->family = 2;
    sa->port = HtoNs(port);
    sa->addr = W40_SWAP32(ip);
    return 0;
}

#pragma thumb reset
