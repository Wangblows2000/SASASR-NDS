#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; } UnkEnt_0204b7a8;
extern UnkEnt_0204b7a8 *sScriptSlotPtrs[];
BOOL ScriptManager_IsRunning(u32 key) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (key == sScriptSlotPtrs[i]->f0) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
