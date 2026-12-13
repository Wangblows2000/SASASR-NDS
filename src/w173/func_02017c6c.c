#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_02017c6c;
typedef struct { u32 f0; u32 f4; } UnkTab_021149d0;
typedef struct { u8 pad0[0x5c]; u8 f5c; } UnkObj_02017c6c;

extern UnkTab_021149d0 data_021149d0;

#pragma thumb on

void func_02017c6c(UnkObj_02017c6c *o, UnkHash_02017c6c h, u8 v)
{
    if (h.v == data_021149d0.f4) {
        o->f5c = v;
    }
}

#pragma thumb reset
