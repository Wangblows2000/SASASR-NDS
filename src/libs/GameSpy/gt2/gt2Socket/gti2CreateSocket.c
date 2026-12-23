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

void SocketStartUp(void);
BOOL gt2StringToAddress(const char *host, u32 *addr, u16 *port);
void *gsimalloc(u32 size);
void memset(void *p, s32 v, u32 n);
void *TableNew2(s32 a, s32 b, s32 c, void *f0, void *f1, s32 d);
void gsifree(void *p);
void *ArrayNew(s32 a, s32 b, void *cmp);
void TableFree(void *p);
s32 socket(s32 a, s32 b, s32 c);
void ArrayFree(void *p);
s32 bind(s32 sock, UnkAddr_020aec2c *sa, s32 len);
void closesocket(s32 sock);
void getsockname(s32 sock, UnkAddr_020aec2c *sa, s32 *len);
void gti2ConnectionHash(void);
void gti2ConnectionCompare(void);
void gti2ConnectionFree(void);

static inline void clr8(u32 *p) {
    p[0] = 0;
    p[1] = 0;
}

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

s32 gti2CreateSocket(UnkStruct_020aec2c **out, const char *host, s32 sz1, s32 sz2, s32 a4, s32 mode) {
    UnkAddr_020aec2c sa;
    u32 addr;
    s32 namelen;
    u16 port;
    UnkStruct_020aec2c *c;

    SocketStartUp();
    if (sz2 == 0) {
        sz2 = 0x10000;
    }
    if (sz1 == 0) {
        sz1 = 0x10000;
    }
    if (!gt2StringToAddress(host, &addr, &port)) {
        return 4;
    }
    c = gsimalloc(sizeof(UnkStruct_020aec2c));
    if (c == NULL) {
        return 1;
    }
    memset(c, 0, sizeof(UnkStruct_020aec2c));
    c->sock = -1;
    c->f3c = sz2;
    c->f38 = sz1;
    c->f24 = a4;
    c->fc = TableNew2(4, 0x20, 2, gti2ConnectionHash, gti2ConnectionCompare, 0);
    if (c->fc == NULL) {
        gsifree(c);
        return 1;
    }
    c->f10 = ArrayNew(4, 4, gti2ConnectionFree);
    if (c->f10 == NULL) {
        TableFree(c->fc);
        gsifree(c);
        return 1;
    }
    c->sock = socket(2, 2, 0);
    c->f40 = mode;
    if (mode == 3) {
        c->f44 = 0;
    } else {
        c->f44 = mode;
    }
    if (c->sock == -1) {
        TableFree(c->fc);
        ArrayFree(c->f10);
        gsifree(c);
        return 3;
    }
    {
    { u32 *w = (u32 *)&sa; w[0] = 0; w[1] = 0; }
    sa.family = 2;
    sa.addr = addr;
    sa.port = NTOHS(port);
    if (mode != 3 && bind(c->sock, &sa, 8) == -1) {
        closesocket(c->sock);
        TableFree(c->fc);
        ArrayFree(c->f10);
        gsifree(c);
        return 3;
    }
    namelen = 8;
    getsockname(c->sock, &sa, &namelen);
    c->addr = sa.addr;
    c->port = NTOHS(sa.port);
    }
    *out = c;
    return 0;
}

#pragma thumb reset
