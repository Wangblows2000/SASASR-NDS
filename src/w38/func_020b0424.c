#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 addr;
} InAddr_020b0424;

typedef struct {
    u8 pad0[0x10];
    s32 state;
    u8 pad14[0x10];
    u32 f24;
    u8 pad28[8];
    u32 ip;
    u16 port;
    u16 pad36;
    void (*cb)(s32, void *);
    u32 pad3c;
    void *cbArg;
} UnkStruct_020b0424_c;

typedef struct {
    u8 pad0[0xc];
    InAddr_020b0424 ip;
    u16 port;
    u8 pad12;
    u8 status;
} UnkStruct_020b0424_m;

extern char data_02111a30[];
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
char *func_020b8e1c(InAddr_020b0424 ip);
void func_020b0384(UnkStruct_020b0424_c *c, void *addr);
void func_020afb80(UnkStruct_020b0424_c *c, s32 err, s32 a, s32 b);
void func_020afe04(UnkStruct_020b0424_c *c);

void func_020b0424(UnkStruct_020b0424_c *c, UnkStruct_020b0424_m *m, void *addr) {
    u16 port = m->port;
    func_0209c578(7, 0, 8, data_02111a30, m->status, func_020b8e1c(m->ip), (u16)(((port >> 8) & 0xff) | ((port << 8) & 0xff00)));
    if (m->status == 0) {
        func_020b0384(c, addr);
    }
    if (c->state < 2) {
        if (m->status != 0) {
            s32 err = 4;
            if (m->status == 1) {
                err = 1;
            } else if (m->status == 2) {
                err = 2;
            }
            func_020afb80(c, err, -1, 0);
            return;
        }
        c->ip = m->ip.addr;
        c->port = ((m->port >> 8) & 0xff) | ((m->port << 8) & 0xff00);
        c->f24 = 0;
        c->state = 2;
        c->cb(2, c->cbArg);
        func_020afe04(c);
    }
}

#pragma thumb reset
