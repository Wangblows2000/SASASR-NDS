#include <nitro/types.h>
#include <w40/swap.h>

typedef struct {
    u8 len;
    u8 family;
    s16 port;
    u32 addr;
} UnkStruct_SockAddr;

typedef struct {
    u8 pad[0xb0];
    s16 port;
} UnkStruct_Sock;

u32 func_020b8658(void);

#pragma thumb on

static inline u16 HtoNs(u16 x) {
    return W40_SWAP16(x);
}

s32 func_020b8bc8(UnkStruct_Sock *s, UnkStruct_SockAddr *sa) {
    u32 ip;
    s16 port;

    if (s == NULL) {
        return -39;
    }
    ip = func_020b8658();
    port = (u16)(s != NULL ? s->port : 0);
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
