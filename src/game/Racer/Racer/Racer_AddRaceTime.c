#include <nitro/types.h>

typedef struct {
    u8 pad0[0xaa8];
    s32 faa8;
    s32 faac;
} UnkStruct_02029940;

extern void *data_027e018c;
BOOL NetManager_GetLinkType(void *mgr);

#pragma thumb on

s32 Racer_AddRaceTime(UnkStruct_02029940 *p, s32 a)
{
    if (NetManager_GetLinkType(data_027e018c) == 0) {
        p->faa8 += a;
    } else {
        p->faac += a;
        p->faa8 += a;
    }
    return p->faa8;
}

#pragma thumb reset
