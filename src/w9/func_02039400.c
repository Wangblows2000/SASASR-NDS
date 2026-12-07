#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02039400 {
    s32 x;
    s32 y;
    s32 z;
    u16 color;
} UnkStruct_02039400;

typedef struct UnkStruct_027e011c {
    u32 unk0;
    u32 lightVec;
    u8 unk8[0x60];
    u32 flags;
} UnkStruct_027e011c;

typedef struct UnkStruct_027e009c {
    u8 unk0[0x4c];
    u32 lightColor;
} UnkStruct_027e009c;

extern UnkStruct_027e011c data_027e011c;
extern UnkStruct_027e009c data_027e009c;

void func_02039400(UnkStruct_02039400 *p) {
    data_027e011c.lightVec = (((s16)p->x >> 3) & 0x3ff) | ((((s16)p->y >> 3) & 0x3ff) << 10) | ((((s16)p->z >> 3) & 0x3ff) << 20);
    data_027e009c.lightColor = p->color;
    data_027e011c.flags |= 2;
}

#pragma thumb reset
