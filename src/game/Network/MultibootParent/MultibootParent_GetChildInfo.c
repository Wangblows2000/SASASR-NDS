#include <nitro/types.h>

typedef struct {
    u8 b[0x1e];
} UnkEnt_02040dfc;

typedef struct {
    u16 pad0;
    u16 mask;
    u8 pad4[0xa];
    UnkEnt_02040dfc ent[1];
} UnkStruct_02040dfc;

#pragma thumb on
UnkEnt_02040dfc *MultibootParent_GetChildInfo(UnkStruct_02040dfc *p, s32 i)
{
    if (p->mask & (1 << i))
        return &p->ent[i - 1];
    return NULL;
}
#pragma thumb reset
