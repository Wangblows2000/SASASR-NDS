#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 state;
    u64 mul;
    u64 add;
} UnkRng_02021d34;

typedef struct {
    u8 pad0[0x211];
    u8 f211;
    u8 pad212[2];
    u32 f214;
    u8 pad218[4];
    u32 f21c;
    u32 f220;
    u32 f224;
    u32 f228;
    u32 f22c;
} UnkStruct_02021d34;

extern u8 *data_027e0064;
extern u8 *data_027e006c;
extern UnkRng_02021d34 data_02115134;
void func_020211dc(UnkStruct_02021d34 *);
void func_02007e44(void *, s32);
void func_02031f70(void *, u32, s32);

static inline u32 Rand_02021d34(u32 max) {
    data_02115134.state = data_02115134.mul * data_02115134.state + data_02115134.add;
    return (u32)(((data_02115134.state >> 32) * max) >> 32);
}

void func_02021d34(UnkStruct_02021d34 *p) {
    func_020211dc(p);
    *(u32 *)(data_027e0064 + 0xb10) = 1;
    func_02007e44(*(void **)(data_027e006c + 0x4c), 5);
    func_02031f70(data_027e006c, *(u32 *)(data_027e0064 + 0xb20), 1);
    p->f21c = 0;
    p->f22c = 0;
    p->f214 = 0;
    p->f211 = 1;
    p->f228 = 0;
    p->f220 = Rand_02021d34(256);
    p->f224 = Rand_02021d34(256);
}

#pragma thumb reset
