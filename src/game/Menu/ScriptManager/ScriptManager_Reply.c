#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u8 pad4[0x38]; u8 f3c; u8 pad3d[3]; u8 f40[8]; } UnkEnt_0204b48c;
extern UnkEnt_0204b48c *sScriptSlotPtrs[];
void ScriptVariant_Assign(void *, void *);
BOOL ScriptManager_Reply(u32 key, void *v) {
    s32 i;
    for (i = 0; i < 6; i++) {
        UnkEnt_0204b48c *e = sScriptSlotPtrs[i];
        if (e->f0 == key && e->f3c == 0) {
            e->f3c = 1;
            ScriptVariant_Assign(e->f40, v);
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
