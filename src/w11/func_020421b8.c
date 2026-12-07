#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_020421b8_sub;

u8 *func_0204042c(u32 a, s32 b, s32 c);
void func_02040484(u32 a, u8 *m);
void func_02042a08(u32 a, u32 idx);

static inline BOOL isActive(UnkStruct_020421b8_sub *p, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return p->c1;
}

static inline void deact(u8 *o, u32 idx)
{
    UnkStruct_020421b8_sub *p = ((UnkStruct_020421b8_sub **)(o + 8))[idx];
    u8 *m;
    if (isActive(p, idx)) {
        p->c1 = 0;
        *(u32 *)(o + 0xd0) &= ~(1 << idx);
        if (idx == o[0xd5]) {
            o[0xd4] = 0;
            o[0xd5] = 0;
            m = func_0204042c(*(u32 *)(o + 4), 10, 0);
        } else {
            m = func_0204042c(*(u32 *)(o + 4), 11, 1);
            m[0xc] = idx;
        }
        func_02040484(*(u32 *)(o + 4), m);
        func_02042a08(*(u32 *)(o + 0x3f8), idx);
    }
}

void func_020421b8(u8 *o)
{
    if (o[0xd4] != 0) {
        deact(o, o[0xd5]);
    }
}

#pragma thumb reset
