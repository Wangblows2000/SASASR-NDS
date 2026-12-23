#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02042958_sub;

static inline BOOL isActive(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_02042958_sub **)(o + 8))[idx]->c1;
}

BOOL NetSession_AreAllInState(u8 *o, u32 val)
{
    BOOL r = TRUE;
    u32 i;
    for (i = 0; i < 4; i++) {
        if (isActive(o, i) && val != ((u32 *)(o + 0x3d8))[i]) {
            r = FALSE;
            break;
        }
    }
    return r;
}

#pragma thumb reset
