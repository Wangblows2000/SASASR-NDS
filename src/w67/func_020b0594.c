#include <nitro/types.h>

#pragma thumb on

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

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
u32 func_0209c198(void);
void func_020af9e8(s32 sock, u32 addr, u16 port, void *data, s32 len);
void func_020b0118(s32 a);

void func_020b0594(UnkStruct_020b0594 *c, UnkMsg_020b0594 *m, UnkAddr_020b0594 *from) {
    switch (m->type) {
    case 1:
        if (m->fc > 3) {
            return;
        }
        func_0209c578(7, 0, 8, data_02111aac, m->fc);
        c->f14[m->fc] = 1;
        if (c->f10 == 0 && c->f14[1] && c->f14[2] && c->f14[3] && (c->f4 == -1 || c->f14[0])) {
            c->f10 = 1;
            c->f2c = func_0209c198() + 10000;
            c->f38(c->f10, c->f40);
        }
        break;
    case 2:
        func_0209c578(7, 0, 8, data_02111ac8);
        m->type = 3;
        func_020af9e8(c->sock, from->addr, ((from->port >> 8) & 0xff) | ((from->port << 8) & 0xff00), m, 0x15);
        break;
    case 14:
        func_0209c578(7, 0, 8, data_02111ad4);
        c->f10 = 6;
        c->f3c(c->f44, c->f48, c->f4c, c->f40);
        if (c->f4 == -1) {
            c->sock = -1;
        }
        func_020b0118(c->f8);
        break;
    }
}

#pragma thumb reset
