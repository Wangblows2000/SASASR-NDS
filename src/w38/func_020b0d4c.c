#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkSockAddr_020b0d4c;

typedef struct {
    u8 pad[0xc];
    u32 **list;
} UnkHost_020b0d4c;

extern char data_02112b84[];
u32 func_0209be34(const char *name);
s32 func_020e3870(const char *a, const char *b);
UnkHost_020b0d4c *func_020b8b48(const char *name);

static inline u16 HtoNs_020b0d4c(u16 v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

BOOL func_020b0d4c(const char *name, s32 port, UnkSockAddr_020b0d4c *sa, UnkHost_020b0d4c **out) {
    UnkHost_020b0d4c *h = 0;
    sa->family = 2;
    sa->port = HtoNs_020b0d4c(port);
    if (name == 0) {
        sa->addr = 0;
    } else {
        sa->addr = func_0209be34(name);
    }
    if (sa->addr == (u32)-1 && func_020e3870(name, data_02112b84) != 0) {
        h = func_020b8b48(name);
        if (h == 0) {
            return FALSE;
        }
        sa->addr = *h->list[0];
    }
    if (out != 0) {
        *out = h;
    }
    return TRUE;
}

#pragma thumb reset
