#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_02017d5c;
typedef struct { u32 f0; u32 f4; } UnkTab_02104480;
typedef struct { u8 pad0[0x50]; u16 f50; } UnkObj_02017d5c;

extern UnkTab_02104480 data_02104480;

#pragma thumb on

void func_02017d5c(UnkObj_02017d5c *o, UnkHash_02017d5c h, u16 v)
{
    if (h.v == data_02104480.f4) {
        o->f50 = v;
    }
}

#pragma thumb reset
