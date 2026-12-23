#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02051a08;

extern u8 *gGameData;
BOOL SaveData_GetBit(void *, u32, void *);
void ScriptVariant_SetInt(void *, s32);

static inline BOOL Has_02051a08(u8 i)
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
void ScriptNet_GetPendingUploadTrack(void *unused, UnkReq_02051a08 *o)
{
    s32 want = o->fc[0];
    s32 n = 0;
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (Has_02051a08(i)) {
            if (n == want) {
                ScriptVariant_SetInt(o->f14, i);
                return;
            }
            n++;
        }
    }
    ScriptVariant_SetInt(o->f14, -1);
}
#pragma thumb reset
