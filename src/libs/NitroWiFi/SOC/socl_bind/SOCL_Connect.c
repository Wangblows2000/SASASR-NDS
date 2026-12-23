#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xa8];
    int fa8;
    volatile s16 flags;
    s8 fae;
    s8 type;
    u16 fb0;
    volatile u16 port;
    volatile u32 addr;
} W68Sock;

extern u32 CPSMyIp;
extern u32 CPSNetMask;
extern int SOCLiResultCodeInConnecting;

int SOCL_SocketIsInvalid(W68Sock *s);
int SOCLi_ExecBindCommand(W68Sock *s);

static inline BOOL W68_SockValid(W68Sock *s) {
    BOOL r = FALSE;
    if (s != 0) {
        r = (s->flags & 1) ? TRUE : FALSE;
    }
    return r;
}

static inline BOOL W68_IsStream(W68Sock *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

static inline BOOL W68_IsBcast(u32 a) {
    if (((a ^ CPSMyIp) & CPSNetMask) != 0) {
        if (a == 0xffffffff) {
            return TRUE;
        }
        return FALSE;
    }
    if (~CPSNetMask == (a & ~CPSNetMask)) {
        return TRUE;
    }
    return FALSE;
}

int SOCL_Connect(W68Sock *s, u16 port, u32 addr) {
    int r;
    if (SOCL_SocketIsInvalid(s) != 0 || (s->flags & 8)) {
        return -28;
    }
    if (!W68_SockValid(s)) {
        return -39;
    }
    if (W68_IsStream(s)) {
        if ((addr & 0xf0000000) == 0xe0000000 || W68_IsBcast(addr)) {
            return -28;
        }
        if (s->flags & 4) {
            if (s->fae == 1) {
                return -30;
            }
            return 0;
        }
        if (s->flags & 2) {
            if (s->flags & 0x40) {
                return s->fa8;
            }
            return SOCLiResultCodeInConnecting;
        }
        s->port = port;
        s->addr = addr;
        r = SOCLi_ExecBindCommand(s);
        if (s->fae != 1 && r >= 0) {
            r = -26;
        }
        return r;
    }
    s->port = port;
    s->addr = addr;
    return 0;
}

#pragma thumb reset
