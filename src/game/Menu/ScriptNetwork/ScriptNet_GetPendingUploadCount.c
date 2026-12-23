#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    u8 f10[1];
} UnkReq_02051180;

extern u8 *gGameData;
BOOL SaveData_GetBit(void *, u32, void *);
void ScriptVariant_SetInt(void *, s32);

static inline BOOL Has_02051180(u8 i)
{
    u8 *q;
    if (i >= 0x18)
        return FALSE;
    q = gGameData + 0x126;
    if (q == 0)
        return FALSE;
    if (SaveData_GetBit(gGameData + 0x174, i, q + 0x48))
        return TRUE;
    return FALSE;
}

#pragma thumb on
void ScriptNet_GetPendingUploadCount(void *unused, u8 *o)
{
    u8 i;
    u8 n = 0;
    for (i = 0; i < 0x18; i++) {
        if (Has_02051180(i))
            n++;
    }
    ScriptVariant_SetInt(o + 0x14, n);
}
#pragma thumb reset
