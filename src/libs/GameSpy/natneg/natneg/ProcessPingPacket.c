/* PAIR TU: ProcessConnectPacket + ProcessPingPacket (adjacent in ROM, same original TU).
 * ProcessPingPacket only matches when dsi/1.1 compiles ProcessConnectPacket first in the same file:
 * the thumb `adds rX,rY,#4; ldr rX,[rX]` -> `ldr rX,[rY,#4]` fold depends on compiler
 * state left by the previous function. Integrate by replacing src/w38/ProcessConnectPacket.c. */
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

void ProcessConnectPacket(UnkStruct_020b0424_c *c, UnkStruct_020b0424_m *m, void *addr) {
    u16 port = m->port;
    gsDebugFormat(7, 0, 8, data_02111a30, m->f13, SOC_InetNtoA(*(InAddr_020b0424 *)&m->ip), (u16)SWAP16(port));
    if (m->f13 == 0) {
        SendConnectAck(c, addr);
    }
    if (c->state < 2) {
        if (m->f13 != 0) {
            s32 err = 4;
            if (m->f13 == 1) {
                err = 1;
            } else if (m->f13 == 2) {
                err = 2;
            }
            StartReport(c, err, -1, 0);
        } else {
            c->ip = m->ip;
            c->port = SWAP16(m->port);
            c->f24 = 0;
            c->state = 2;
            c->cb(2, c->cbArg);
            SendPingPacket(c);
        }
    }
}

void ProcessPingPacket(UnkStruct_020b0424_c *c, UnkStruct_020b0424_m *m, SockAddr_020b04d0 *from) {
    if (c->state >= 2) {
        u16 port = from->port;
        gsDebugFormat(7, 0, 8, data_02111a64, SOC_InetNtoA(from->ip), (u16)SWAP16(port), m->f12, m->f13);
        c->ip = from->ip.addr;
        c->port = SWAP16(from->port);
        c->f36 = 1;
        if (m->f12 == 0) {
            SendPingPacket(c);
            return;
        }
        if (c->state == 2) {
            gsDebugFormat(7, 0, 8, data_02111a98);
            if (c->f37 == 0) {
                SendPingPacket(c);
            }
            c->state = 3;
            c->time = current_time() + 5000;
            return;
        }
        if (m->f13 == 0) {
            SendPingPacket(c);
        }
    }
}

#pragma thumb reset
