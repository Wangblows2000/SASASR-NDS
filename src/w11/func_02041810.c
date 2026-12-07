#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02041810_sub;

void func_020d5174(void *dst, s32 c, u32 n);

static inline void clr(UnkStruct_02041810_sub *p)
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

void func_02041810(u8 *o)
{
    u32 i;
    for (i = 0; i < 4; i++) {
        clr(((UnkStruct_02041810_sub **)(o + 8))[i]);
    }
    o[0xd5] = 0;
    for (i = 0; i < 4; i++) {
        *(u32 *)(o + 0x100 + i * 4) = 0;
    }
    func_020d5174(o + 0x70, 0, 0x60);
    func_020d5174(o + 0x158, 0, 0x140);
    func_020d5174(o + 0x298, 0, 0x140);
    o[0xd4] = 0;
    if (*(u32 *)(o + 0xd0) != 0) {
        *(u32 *)(o + 0xd0) = 0;
    }
    *(u32 *)(o + 0x464) = 0;
    *(u32 *)(o + 0x460) = 0;
    o[0x46c] = 0;
}

#pragma thumb reset
