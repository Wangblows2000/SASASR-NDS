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
u32 inet_addr(const char *name);
s32 strcmp(const char *a, const char *b);
UnkHost_020b0d4c *SOC_GetHostByName(const char *name);

static inline u16 HtoNs_020b0d4c(u16 v) {
    return ((v >> 8) & 0xff) | ((v << 8) & 0xff00);
}

BOOL get_sockaddrin_qr2(const char *name, s32 port, UnkSockAddr_020b0d4c *sa, UnkHost_020b0d4c **out) {
    UnkHost_020b0d4c *h = 0;
    sa->family = 2;
    sa->port = HtoNs_020b0d4c(port);
    if (name == 0) {
        sa->addr = 0;
    } else {
        sa->addr = inet_addr(name);
    }
    if (sa->addr == (u32)-1 && strcmp(name, data_02112b84) != 0) {
        h = SOC_GetHostByName(name);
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
