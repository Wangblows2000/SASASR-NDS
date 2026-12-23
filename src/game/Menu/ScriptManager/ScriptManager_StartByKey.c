#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 f8[0x40]; } UnkEnt_0204b6a0;
typedef struct { u8 pad[0x14]; s32 f14; } UnkStruct_0204b6a0;
extern UnkStruct_0204b6a0 sScriptManager;
extern u8 data_02118498[];
extern UnkEnt_0204b6a0 *volatile sScriptSlotPtrs[];
void *ScriptLibrary_Find(void *, u32);
void ScriptThread_SetProgram(void *, void *, s32);
BOOL ScriptThread_Start(void *, void *);
void ScriptThread_Stop(void *, s32);
void *ScriptManager_StartByKey(u32 key, u32 x) {
    void *r;
    s32 i;
    r = ScriptLibrary_Find(data_02118498, key);
    for (i = 0; i < 6; i++) {
        UnkEnt_0204b6a0 *e = sScriptSlotPtrs[i];
        if (e->f0 == 0) {
            e->f0 = key;
            sScriptSlotPtrs[i]->f4 = x;
            ScriptThread_SetProgram(sScriptSlotPtrs[i]->f8, r, 1);
            e = sScriptSlotPtrs[i];
            if (ScriptThread_Start(e->f8, e)) {
                ScriptThread_Stop(sScriptSlotPtrs[i]->f8, 0);
                sScriptSlotPtrs[i]->f0 = 0;
            } else {
                sScriptManager.f14 = i;
            }
            return sScriptSlotPtrs[i]->f8;
        }
    }
    return NULL;
}
#pragma thumb reset
