#include <nitro/types.h>

typedef struct { u32 v; } Hash_02032200;

typedef struct {
    u8 pad0[0x50];
    u8 f50;
} UnkStruct_02032200;

extern u32 kIntroCamHash;

#pragma thumb on

void ReplayCamera_SetBoolProperty(UnkStruct_02032200 *p, Hash_02032200 h, u8 v)
{
    if (h.v == kIntroCamHash)
        p->f50 = v;
}

#pragma thumb reset
