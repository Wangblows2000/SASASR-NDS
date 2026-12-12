#include <nitro/types.h>

typedef struct {
    u16 f0;
    u8 pad2[0x14];
} UnkEnt_0204a6e4;

typedef struct {
    u8 pad0[0x78c];
    u8 f78c;
    u8 f78d;
} UnkStruct_0204a6e4;

extern void *data_027e018c;
s32 func_02042fb8(void *);
u8 *func_02042ecc(void *);
UnkEnt_0204a6e4 *func_02047200(void *);
void func_0204720c(void *);
void *func_02043154(void *);
BOOL func_02041f6c(void *, u32);
u16 *func_020417f0(void *, u32);
void func_020d5208(const void *src, void *dst, u32 n);

#pragma thumb on
void func_0204a6e4(UnkStruct_0204a6e4 *o) {
    BOOL changed;
    UnkEnt_0204a6e4 *tab;
    u32 i;
    if (func_02042fb8(data_027e018c) != 1) {
        return;
    }
    changed = FALSE;
    if (func_02042ecc(data_027e018c) == 0) {
        return;
    }
    tab = func_02047200(func_02042ecc(data_027e018c));
    for (i = 0; i < 4; i++) {
        if (func_02041f6c(func_02043154(data_027e018c), i) == 0) {
            if (tab[i].f0 != 0) {
                tab[i].f0 = 0;
                changed = TRUE;
            }
        } else if (tab[i].f0 == 0) {
            u16 *src = func_020417f0(func_02043154(data_027e018c), i);
            if (*src != 0) {
                func_020d5208(src, &tab[i], 0x16);
                changed = TRUE;
            }
        }
    }
    if (o->f78c) {
        *(u16 *)((u8 *)tab + 0x5a) = 4;
        changed = TRUE;
        o->f78c = 0;
    }
    if (changed) {
        o->f78d = 1;
    }
    if (o->f78d) {
        BOOL idle = func_02042ecc(data_027e018c)[0x31d1] == 0;
        if (idle) {
            func_0204720c(func_02042ecc(data_027e018c));
            o->f78d = 0;
        }
    }
}
#pragma thumb reset
