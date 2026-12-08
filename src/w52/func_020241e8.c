#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    u8 f3c_0 : 1;
} UnkA_020241e8;

typedef struct {
    u8 pad0[8];
    u8 *f8;
    s32 fc;
} UnkObj_020241e8;

extern u8 *data_027e0064;
extern u8 *data_027e006c;
void func_0202b428(u8 *, s32, s32);
u32 func_02031f90(u8 *);
void func_02031f70(u8 *, s32, s32);
void func_0205e214(u32, s32 *);
void func_0205e118(u32, s32, s32);
s32 func_02031f28(u8 *);
void func_02007654(void *, u32, s32, s32);

void func_020241e8(UnkObj_020241e8 *o, UnkA_020241e8 *a, u8 *e) {
    u8 *g;
    s32 v;

    if (e[0xace] != 0) {
        return;
    }
    if (!a->f3c_0) {
        return;
    }
    if (e[0x975] == 0) {
        e[0x975] = 1;
    }
    func_0202b428(e, 1, 1);
    e[0x810] = 0;
    e[0xace] = 1;
    e[0x7e8] = 0;
    o->fc = *(s32 *)(o->f8 + 0xaa8);
    g = data_027e0064 + 0xacc;
    if (func_02031f90(data_027e006c) < *(s32 *)(g + 0x54) / 2) {
        func_02031f70(data_027e006c, *(s32 *)(data_027e0064 + 0xb20), 1);
    }
    v = 0x1000;
    func_0205e214(0x919ec5a3, &v);
    func_0205e118(0x919ec5a3, 0, 0);
    if (func_02031f28(data_027e006c) > 1) {
        func_02007654(*(void **)(data_027e006c + 0x4c), 0xe35153f9, *(s32 *)(e + 0xba0) - 100, 60);
    }
}

#pragma thumb reset
