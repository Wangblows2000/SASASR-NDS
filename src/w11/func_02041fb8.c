#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02041fb8_sub;

extern u32 data_027e018c;
void func_020d5174(void *dst, s32 c, u32 n);
void func_020d5040(u32 v, void *dst, u32 n);
u8 *func_0204042c(u32 a, s32 b, s32 c);
void func_02040484(u32 a, u8 *m);
void func_02042a2c(u32 a, u32 idx, s32 c);
s32 func_02042fb8(u32 a);
s32 func_020751c8(void *p);

static inline void clr(UnkStruct_02041fb8_sub *p)
{
    u32 j;
    for (j = 0; j < 3; j++) {
        if (j != 2) {
            func_020d5174(p->a[j], 0, 0x40);
        }
    }
    p->c0 = 0;
    p->c1 = 0;
}

void func_02041fb8(u8 *o, u32 idx)
{
    UnkStruct_02041fb8_sub *p = ((UnkStruct_02041fb8_sub **)(o + 8))[idx];
    u8 *m;
    clr(p);
    p->c1 = 1;
    *(u32 *)(o + 0xd0) |= 1 << idx;
    func_020d5040(0, o + 0x70 + idx * 0x18, 0x18);
    m = func_0204042c(*(u32 *)(o + 4), 7, 1);
    m[0xc] = idx;
    func_02040484(*(u32 *)(o + 4), m);
    func_02042a2c(*(u32 *)(o + 0x3f8), idx, 1);
    if (func_02042fb8(data_027e018c) == 1 || func_02042fb8(data_027e018c) == 2) {
        if (func_020751c8(o + 0x3fc)) {
            func_02042a2c(*(u32 *)(o + 0x3f8), idx, 2);
        }
    }
}

#pragma thumb reset
