#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 f8[0x40]; } UnkEnt_0204b730;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkRec_0204b730;
extern UnkEnt_0204b730 *sScriptSlotPtrs[];
extern UnkRec_0204b730 sMessages[];
extern u8 kScriptNil[];
void ScriptVariant_Assign(void *, void *);
void ScriptThread_Stop(void *, s32);
void ScriptManager_Stop(u32 key) {
    s32 j;
    s32 i;
    u32 k;
    for (j = 0; j < 6; j++) {
        k = sScriptSlotPtrs[j]->f0;
        if (key == k) {
            for (i = 0; i < 16; i++) {
                UnkRec_0204b730 *d = &sMessages[i];
                if (d->fc != 0 && d->f8 == k) {
                    d->fc = 0;
                    ScriptVariant_Assign(d->f10, kScriptNil);
                }
            }
            ScriptThread_Stop(sScriptSlotPtrs[j]->f8, 0);
            sScriptSlotPtrs[j]->f0 = 0;
        }
    }
}
#pragma thumb reset
