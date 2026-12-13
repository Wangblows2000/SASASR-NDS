#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020aec2c;

typedef struct {
    s32 sock;
    u32 addr;
    u16 port;
    u8 pad0a[2];
    void *fc;
    void *f10;
    u8 pad14[0x10];
    s32 f24;
    u8 pad28[0x10];
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    u8 pad48[4];
} UnkStruct_020aec2c;

void func_0209c190(void);
BOOL func_020af1f8(const char *host, u32 *addr, u16 *port);
void *func_0209c67c(u32 size);
void func_020e12e0(void *p, s32 v, u32 n);
void *func_0209b104(s32 a, s32 b, s32 c, void *f0, void *f1, s32 d);
void func_0209c69c(void *p);
void *func_0209adf8(s32 a, s32 b, void *cmp);
void func_0209b150(void *p);
s32 func_0209bd00(s32 a, s32 b, s32 c);
void func_0209ae30(void *p);
s32 func_0209bd30(s32 sock, UnkAddr_020aec2c *sa, s32 len);
void func_0209bd10(s32 sock);
void func_0209be18(s32 sock, UnkAddr_020aec2c *sa, s32 *len);
void func_020aebc8(void);
void func_020aebdc(void);
void func_020aebf8(void);

static inline void clr8(u32 *p) {
    p[0] = 0;
    p[1] = 0;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

s32 func_020aec2c(UnkStruct_020aec2c **out, const char *host, s32 sz1, s32 sz2, s32 a4, s32 mode) {
    UnkAddr_020aec2c sa;
    u32 addr;
    s32 namelen;
    u16 port;
    UnkStruct_020aec2c *c;

    func_0209c190();
    if (sz2 == 0) {
        sz2 = 0x10000;
    }
    if (sz1 == 0) {
        sz1 = 0x10000;
    }
    if (!func_020af1f8(host, &addr, &port)) {
        return 4;
    }
    c = func_0209c67c(sizeof(UnkStruct_020aec2c));
    if (c == NULL) {
        return 1;
    }
    func_020e12e0(c, 0, sizeof(UnkStruct_020aec2c));
    c->sock = -1;
    c->f3c = sz2;
    c->f38 = sz1;
    c->f24 = a4;
    c->fc = func_0209b104(4, 0x20, 2, func_020aebc8, func_020aebdc, 0);
    if (c->fc == NULL) {
        func_0209c69c(c);
        return 1;
    }
    c->f10 = func_0209adf8(4, 4, func_020aebf8);
    if (c->f10 == NULL) {
        func_0209b150(c->fc);
        func_0209c69c(c);
        return 1;
    }
    c->sock = func_0209bd00(2, 2, 0);
    c->f40 = mode;
    if (mode == 3) {
        c->f44 = 0;
    } else {
        c->f44 = mode;
    }
    if (c->sock == -1) {
        func_0209b150(c->fc);
        func_0209ae30(c->f10);
        func_0209c69c(c);
        return 3;
    }
    {
    { u32 *w = (u32 *)&sa; w[0] = 0; w[1] = 0; }
    sa.family = 2;
    sa.addr = addr;
    sa.port = NTOHS(port);
    if (mode != 3 && func_0209bd30(c->sock, &sa, 8) == -1) {
        func_0209bd10(c->sock);
        func_0209b150(c->fc);
        func_0209ae30(c->f10);
        func_0209c69c(c);
        return 3;
    }
    namelen = 8;
    func_0209be18(c->sock, &sa, &namelen);
    c->addr = sa.addr;
    c->port = NTOHS(sa.port);
    }
    *out = c;
    return 0;
}

#pragma thumb reset
