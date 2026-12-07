#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u32 f4;
} UnkSub_0205c434;

typedef struct {
    u8 pad0[0x18];
    void *f18;
} UnkStruct_0210a224;

typedef struct {
    void *vtbl;
    u8 pad4[0x28 - 4];
    void *f28;
    u8 pad2c[0xac - 0x2c];
    u32 fac;
    UnkSub_0205c434 *fb0;
    u32 fb4;
    u8 pad_b8[0xbc - 0xb8];
    u32 fbc;
    u8 fc0;
    u8 pad_c1[0xc8 - 0xc1];
    u32 fc8;
    u8 fcc;
} UnkStruct_0205c434;

extern u8 data_0210a27c[];
extern UnkStruct_0210a224 data_0210a224;

void func_0205b7a0(UnkStruct_0205c434 *p);
void *func_020567ac(u32 size, u32 a, u32 b);

UnkStruct_0205c434 *func_0205c434(UnkStruct_0205c434 *p) {
    func_0205b7a0(p);
    p->vtbl = data_0210a27c;
    p->fb0 = func_020567ac(8, 1, 0);
    p->fb0->f4 = 0;
    p->fb4 = 0;
    p->fac = 0;
    p->f28 = data_0210a224.f18;
    p->fc8 = 2;
    p->fbc = 0;
    p->fc0 = 1;
    p->fcc = 0;
    return p;
}

#pragma thumb reset
