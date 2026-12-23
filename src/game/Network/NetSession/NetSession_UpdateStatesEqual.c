#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a[3][0x40];
    u8 c0;
    u8 c1;
} UnkStruct_02042994_sub;

static inline BOOL isActive(u8 *o, u32 idx)
{
    if (idx >= 4) {
        return FALSE;
    }
    return ((UnkStruct_02042994_sub **)(o + 8))[idx]->c1;
}

void NetSession_UpdateStatesEqual(u8 *o)
{
    BOOL first = TRUE;
    u32 v = 0;
    u32 i;
    o[0x3f4] = 1;
    for (i = 0; i < 4; i++) {
        if (isActive(o, i)) {
            if (first) {
                first = FALSE;
                v = ((u32 *)(o + 0x3d8))[i];
            } else if (v != ((u32 *)(o + 0x3d8))[i]) {
                o[0x3f4] = 0;
                return;
            }
        }
    }
}

#pragma thumb reset
