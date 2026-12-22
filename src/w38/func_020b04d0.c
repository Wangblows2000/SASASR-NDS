/* PAIR TU: func_020b0424 + func_020b04d0 (adjacent in ROM, same original TU).
 * func_020b04d0 only matches when dsi/1.1 compiles func_020b0424 first in the same file:
 * the thumb `adds rX,rY,#4; ldr rX,[rX]` -> `ldr rX,[rY,#4]` fold depends on compiler
 * state left by the previous function. Integrate by replacing src/w38/func_020b0424.c. */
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

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *func_020b8e1c(InAddr_020b0424 ip);
void func_020b0384(UnkStruct_020b0424_c *c, void *addr);
void func_020afb80(UnkStruct_020b0424_c *c, s32 err, s32 a, s32 b);
void func_020afe04(UnkStruct_020b0424_c *c);
u32 func_0209c198(void);

void func_020b0424(UnkStruct_020b0424_c *c, UnkStruct_020b0424_m *m, void *addr) {
    u16 port = m->port;
    func_0209c578(7, 0, 8, data_02111a30, m->f13, func_020b8e1c(*(InAddr_020b0424 *)&m->ip), (u16)SWAP16(port));
    if (m->f13 == 0) {
        func_020b0384(c, addr);
    }
    if (c->state < 2) {
        if (m->f13 != 0) {
            s32 err = 4;
            if (m->f13 == 1) {
                err = 1;
            } else if (m->f13 == 2) {
                err = 2;
            }
            func_020afb80(c, err, -1, 0);
        } else {
            c->ip = m->ip;
            c->port = SWAP16(m->port);
            c->f24 = 0;
            c->state = 2;
            c->cb(2, c->cbArg);
            func_020afe04(c);
        }
    }
}

void func_020b04d0(UnkStruct_020b0424_c *c, UnkStruct_020b0424_m *m, SockAddr_020b04d0 *from) {
    if (c->state >= 2) {
        u16 port = from->port;
        func_0209c578(7, 0, 8, data_02111a64, func_020b8e1c(from->ip), (u16)SWAP16(port), m->f12, m->f13);
        c->ip = from->ip.addr;
        c->port = SWAP16(from->port);
        c->f36 = 1;
        if (m->f12 == 0) {
            func_020afe04(c);
            return;
        }
        if (c->state == 2) {
            func_0209c578(7, 0, 8, data_02111a98);
            if (c->f37 == 0) {
                func_020afe04(c);
            }
            c->state = 3;
            c->time = func_0209c198() + 5000;
            return;
        }
        if (m->f13 == 0) {
            func_020afe04(c);
        }
    }
}

#pragma thumb reset
