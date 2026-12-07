#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x54];
    u16 f54;
} UnkStruct_0205a500_sub;

typedef struct {
    u8 pad0[0x34];
    UnkStruct_0205a500_sub *f34;
    s8 f38;
    u8 pad39[0x60 - 0x39];
    u32 f60;
    u8 pad64[0x6c - 0x64];
    u16 f6c;
    u16 f6e;
    u8 pad70[0x94 - 0x70];
    s8 f94;
    u8 pad95;
    s16 f96;
    s16 f98;
} UnkStruct_0205a500;

typedef struct {
    u8 pad0[8];
    u32 f8;
} UnkStruct_02109c68;

extern u8 data_02109d10[];
extern UnkStruct_02109c68 data_02109c68;

void func_02028d7c(void *p);
void func_020d919c(u32 mask, s32 v);
void func_020d94a4(u32 a);
s16 func_020d9890(s32 v);
void func_020d9184(u32 mask, u8 lo, s32 hi);

s32 func_0205a500(UnkStruct_0205a500 *p) {
    s32 t;
    switch (p->f38) {
    case 0:
        break;
    case 2:
        func_02028d7c(data_02109d10);
        break;
    case 1:
        if (p->f34->f54 <= 1) {
            p->f60 = 0;
        }
        break;
    }
    p->f96 = (p->f60 + data_02109c68.f8) >> 6;
    if (p->f96 < 0) {
        p->f96 = 0;
    } else if (p->f96 > 0x7f) {
        p->f96 = 0x7f;
    }
    func_020d919c(1 << p->f94, p->f96);
    func_020d94a4(0);
    t = p->f6e + p->f6c;
    if (t > 10000) {
        t = 10000;
    }
    p->f98 = func_020d9890(-(t / 100) << 3);
    func_020d9184(1 << p->f94, p->f98, p->f98 >> 8);
    func_020d94a4(0);
    return 0;
}

#pragma thumb reset
