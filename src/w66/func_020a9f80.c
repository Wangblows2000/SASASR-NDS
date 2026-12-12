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
extern char data_0211109c[];
extern char data_02111148[];
extern char data_02111178[];

void *func_0209c67c(u32 size);
void func_020abe88(void *p, const char *msg);
void func_020abe6c(u8 **p, s32 code, const char *msg);
void func_020a5dac(u8 **p, u32 a, s32 type);
s32 func_0209bd00(s32 domain, s32 type, s32 proto);
s32 func_0209bef8(s32 s, s32 v);
Host_020a9f80 *func_020b8b48(const char *name);
s32 func_0209bd68(s32 s, const SockAddr_020a9f80 *addr, s32 len);
s32 func_0209be4c(s32 sock);
u32 func_0209c198(void);

int func_020a9f80(u8 **p, Obj_020a9f80 *x) {
    Sock_020a9f80 *s;
    Host_020a9f80 *h;
    s32 e;
    s = x->s;
    s->size = 0x1000;
    s->buf = func_0209c67c(0x1000 + 1);
    if (s->buf == 0) {
        func_020abe88(p, data_021110dc);
        return 1;
    }
    s->sock = func_0209bd00(2, 1, 0);
    if (s->sock == -1) {
        func_020abe6c(p, 5, data_021110ec);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    if (func_0209bef8(s->sock, 0) == 0) {
        func_020abe6c(p, 5, data_02111114);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    h = func_020b8b48(data_0211109c);
    if (h == 0) {
        func_020abe6c(p, 5, data_02111148);
        func_020a5dac(p, 3, 1);
        return 3;
    }
    {
        SockAddr_020a9f80 addr = {0};
        addr.family = 2;
        addr.addr = **h->addrList;
        addr.port = 0xcd74;
        if (func_0209bd68(s->sock, &addr, 8) == -1) {
            e = func_0209be4c(s->sock);
            if (e != -6 && e != -26 && e != -76) {
                func_020abe6c(p, 5, data_02111178);
                func_020a5dac(p, 3, 1);
                return 3;
            }
        }
    }
    x->f14 = 1;
    s->tick = func_0209c198();
    return 0;
}

#pragma thumb reset
