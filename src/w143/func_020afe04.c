#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} UnkMagic_020afe04;

typedef struct {
    u32 addr;
} UnkInAddr_020afe04;

typedef struct {
    UnkMagic_020afe04 magic;
    u8 ver;
    u8 type;
    u32 id;
    u32 addr;
    u16 port;
    u8 f12;
    u8 f13;
    u8 rest[0x38];
} UnkPkt_020afe04;

typedef struct {
    s32 sock0;
    s32 sock1;
    u32 f8;
    u8 padc[4];
    s32 state;
    u8 pad14[0x14];
    s32 f28;
    u32 f2c;
    UnkInAddr_020afe04 ip;
    u16 port;
    u8 f36;
    u8 f37;
} UnkStruct_020afe04;

extern const UnkMagic_020afe04 data_02111854;
extern char data_02111904[];

char *func_020b8e1c(UnkInAddr_020afe04 ip);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_020af9e8(s32 sock, u32 addr, u16 port, void *data, s32 len);
u32 func_0209c198(void);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))


void func_020afe04(UnkStruct_020afe04 *c) {
    UnkPkt_020afe04 p;
    s32 sock;

    { u8 *d = (u8 *)&p; const u8 *s = (const u8 *)&data_02111854; d[0]=s[0]; d[1]=s[1]; d[2]=s[2]; d[3]=s[3]; d[4]=s[4]; d[5]=s[5]; }
    p.ver = 3;
    p.type = 7;
    p.id = HTONL(c->f8);
    p.addr = c->ip.addr;
    p.port = (u16)(((c->port >> 8) & 0xff) | ((c->port << 8) & 0xff00));
    p.f12 = c->f36;
    p.f13 = (c->state == 2) ? 0 : 1;
    func_0209c578(7, 0, 8, data_02111904, func_020b8e1c(c->ip), c->port, c->f36);
    sock = c->sock1;
    if (sock == -1) {
        sock = c->sock0;
    }
    func_020af9e8(sock, c->ip.addr, c->port, &p, 0x14);
    c->f2c = func_0209c198() + 700;
    c->f28 = 12;
    if (c->f36) {
        c->f37 = 1;
    }
}

#pragma thumb reset
