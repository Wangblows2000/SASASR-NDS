#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SockAddr_020a9f80;

typedef struct {
    u8 pad0[0xc];
    u32 **addrList;
} Host_020a9f80;

typedef struct {
    u8 pad0[4];
    s32 sock;
    char *buf;
    s32 size;
    u8 pad10[0x148 - 0x10];
    u32 tick;
} Sock_020a9f80;

typedef struct {
    u8 pad0[4];
    Sock_020a9f80 *s;
    u8 pad8[0x14 - 8];
    s32 f14;
} Obj_020a9f80;

extern char data_021110dc[];
extern char data_021110ec[];
extern char data_02111114[];
extern char GPSearchManagerHostname[];
extern char data_02111148[];
extern char data_02111178[];

void *gsimalloc(u32 size);
void gpiSetErrorString(void *p, const char *msg);
void gpiSetError(u8 **p, s32 code, const char *msg);
void gpiCallErrorCallback(u8 **p, u32 a, s32 type);
s32 socket(s32 domain, s32 type, s32 proto);
s32 SetSockBlocking(s32 s, s32 v);
Host_020a9f80 *SOC_GetHostByName(const char *name);
s32 connect(s32 s, const SockAddr_020a9f80 *addr, s32 len);
s32 GOAGetLastError(s32 sock);
u32 current_time(void);

int gpiStartProfileSearch(u8 **p, Obj_020a9f80 *x) {
    Sock_020a9f80 *s;
    Host_020a9f80 *h;
    s32 e;
    s = x->s;
    s->size = 0x1000;
    s->buf = gsimalloc(0x1000 + 1);
    if (s->buf == 0) {
        gpiSetErrorString(p, data_021110dc);
        return 1;
    }
    s->sock = socket(2, 1, 0);
    if (s->sock == -1) {
        gpiSetError(p, 5, data_021110ec);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    if (SetSockBlocking(s->sock, 0) == 0) {
        gpiSetError(p, 5, data_02111114);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = SOC_GetHostByName(GPSearchManagerHostname);
    if (h == 0) {
        gpiSetError(p, 5, data_02111148);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    {
        SockAddr_020a9f80 addr = {0};
        addr.family = 2;
        addr.addr = **h->addrList;
        addr.port = 0xcd74;
        if (connect(s->sock, &addr, 8) == -1) {
            e = GOAGetLastError(s->sock);
            if (e != -6 && e != -26 && e != -76) {
                gpiSetError(p, 5, data_02111178);
                gpiCallErrorCallback(p, 3, 1);
                return 3;
            }
        }
    }
    x->f14 = 1;
    s->tick = current_time();
    return 0;
}

#pragma thumb reset
