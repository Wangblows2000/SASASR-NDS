#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 f8[0x40]; } UnkEnt_0204b834;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkRec_0204b834;
typedef struct { u32 f0; u32 f4; u32 f8; } UnkG_0204b834;
extern UnkEnt_0204b834 *sScriptSlotPtrs[];
extern UnkG_0204b834 sScriptManager;
extern UnkRec_0204b834 sMessages[];
extern u8 kScriptNil[];
void ScriptManager_DeliverMessages(void);
BOOL ScriptThread_Update(void *, void *);
void ScriptVariant_Assign(void *, void *);
void ScriptThread_Stop(void *, s32);
void ScriptManager_Update(void) {
    s32 j;
    u32 k;
    s32 i;
    ScriptManager_DeliverMessages();
    for (j = 0; j < 6; j++) {
        if (sScriptSlotPtrs[j]->f0 != 0 && (sScriptManager.f8 == 0 || sScriptSlotPtrs[j]->f4 != 1) &&
            ScriptThread_Update(sScriptSlotPtrs[j]->f8, sScriptSlotPtrs[j])) {
            k = sScriptSlotPtrs[j]->f0;
            for (i = 0; i < 16; i++) {
                UnkRec_0204b834 *d = &sMessages[i];
                if (d->fc != 0 && d->f8 == k) {
                    d->fc = 0;
                    ScriptVariant_Assign(d->f10, kScriptNil);
                }
            }
            ScriptThread_Stop(sScriptSlotPtrs[j]->f8, 0);
            sScriptSlotPtrs[j]->f0 = 0;
        }
    }
    for (i = 0; i < 16; i++) {
        UnkRec_0204b834 *d = &sMessages[i];
        if (d->fc != 0 && d->f8 == 0) {
            d->fc = 0;
            ScriptVariant_Assign(d->f10, kScriptNil);
        }
    }
}
#pragma thumb reset
