/* PAIR TU: ProcessInitPacket + NNProcessData (adjacent in ROM, same original TU).
 * NNProcessData only matches when dsi/1.1 compiles ProcessInitPacket first in the same file:
 * the thumb `adds rX,#4; ldr rX,[rX]` -> `ldr rX,[rX,#4]` fold depends on compiler state
 * left by the previous function. Integrate by replacing src/w67/ProcessInitPacket.c. */
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 addr;
} InAddr_020b0424;

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    InAddr_020b0424 ip;
} SockAddr_020b04d0;

typedef struct {
    u8 pad0[0x10];
    s32 state;          /* 0x10 */
    u8 pad14[0x24 - 0x14];
    u32 f24;            /* 0x24 */
    u8 pad28[0x2c - 0x28];
    u32 time;           /* 0x2c */
    u32 ip;             /* 0x30 */
    u16 port;           /* 0x34 */
    u8 f36;             /* 0x36 */
    u8 f37;             /* 0x37 */
    void (*cb)(s32, void *); /* 0x38 */
    u32 pad3c;
    void *cbArg;        /* 0x40 */
} UnkStruct_020b0424_c;

typedef struct {
    u8 pad0[0xc];
    u32 ip;             /* 0x0c */
    u16 port;           /* 0x10 */
    u8 f12;
    u8 f13;
} UnkStruct_020b0424_m;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

extern char data_02111a30[];
extern char data_02111a64[];
extern char data_02111a98[];

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *SOC_InetNtoA(InAddr_020b0424 ip);
void SendConnectAck(UnkStruct_020b0424_c *c, void *addr);
void StartReport(UnkStruct_020b0424_c *c, s32 err, s32 a, s32 b);
void SendPingPacket(UnkStruct_020b0424_c *c);
u32 current_time(void);
typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b0594;

typedef struct {
    u8 pad0[7];
    u8 type;
    u8 pad8[4];
    u8 fc;
} UnkMsg_020b0594;

typedef struct {
    s32 sock;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s32 f10;
    s32 f14[4];
    u8 pad24[8];
    u32 f2c;
    u8 pad30[8];
    void (*f38)(s32, void *);
    void (*f3c)(s32, s32, void *, void *);
    void *f40;
    s32 f44;
    s32 f48;
    u8 f4c[4];
} UnkStruct_020b0594;

extern char data_02111aac[];
extern char data_02111ac8[];
extern char data_02111ad4[];


typedef struct { u8 b[0x14]; } UnkB14_020b0688;
typedef struct { u8 b[0x15]; } UnkB15_020b0688;
typedef struct { u8 magic[6]; u8 ver; u8 type; u32 id; u8 rest[0x40]; } UnkPkt_020b0688;
extern char data_02111ae4[];
BOOL CheckMagic(u8 *buf);
void *FindNegotiatorForCookie(u32 id);
void SendPacket(s32 sock, u32 addr, u16 port, void *data, s32 len);
void NNCancel(s32 a);
#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))
void ProcessConnectPacket(void*,void*,void*);
void ProcessPingPacket(void*,void*,void*);

void ProcessInitPacket(UnkStruct_020b0594 *c, UnkMsg_020b0594 *m, UnkAddr_020b0594 *from) {
    switch (m->type) {
    case 1:
        if (m->fc > 3) {
            return;
        }
        gsDebugFormat(7, 0, 8, data_02111aac, m->fc);
        c->f14[m->fc] = 1;
        if (c->f10 == 0 && c->f14[1] && c->f14[2] && c->f14[3] && (c->f4 == -1 || c->f14[0])) {
            c->f10 = 1;
            c->f2c = current_time() + 10000;
            c->f38(c->f10, c->f40);
        }
        break;
    case 2:
        gsDebugFormat(7, 0, 8, data_02111ac8);
        m->type = 3;
        SendPacket(c->sock, from->addr, ((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00), m, 0x15);
        break;
    case 14:
        gsDebugFormat(7, 0, 8, data_02111ad4);
        c->f10 = 6;
        c->f3c(c->f44, c->f48, c->f4c, c->f40);
        if (c->f4 == -1) {
            c->sock = -1;
        }
        NNCancel(c->f8);
        break;
    }
}

void NNProcessData(u8 *buf, s32 len, SockAddr_020b04d0 *from) {
    UnkPkt_020b0688 p;
    u8 type;
    void *c;

    if (!CheckMagic(buf)) {
        return;
    }
    type = buf[7];
    gsDebugFormat(7, 0, 8, data_02111ae4, type, len, SOC_InetNtoA(from->ip), (u16)(((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00)));
    if (type == 5 || type == 7) {
        if (len < 0x14) {
            return;
        }
        *(UnkB14_020b0688 *)&p = *(UnkB14_020b0688 *)buf;
        c = FindNegotiatorForCookie(HTONL(p.id));
        if (c == NULL) {
            return;
        }
        if (type == 5) {
            ProcessConnectPacket(c, (void *)&p, (void *)from);
        } else {
            ProcessPingPacket(c, (void *)&p, (void *)from);
        }
        return;
    }
    if (len < 0x15) {
        return;
    }
    *(UnkB15_020b0688 *)&p = *(UnkB15_020b0688 *)buf;
    c = FindNegotiatorForCookie(HTONL(p.id));
    if (c == NULL) {
        return;
    }
    ProcessInitPacket(c, (void *)&p, (void *)from);
}

#pragma thumb reset
