#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u8 pad8[0x40]; } UnkPool_0204b4c8;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 f10[8]; } UnkEnt_0204b4c8;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } UnkHdr_0204b4c8;
extern u32 sScriptManager;
extern UnkPool_0204b4c8 sScriptSlots[];
extern UnkPool_0204b4c8 *sScriptSlotPtrs[];
extern UnkHdr_0204b4c8 sScriptAsset;
extern u8 kScriptNil[];
extern UnkEnt_0204b4c8 sPostedMessages[];
extern UnkEnt_0204b4c8 sMessages[];
void ScriptVariant_Assign(void *, void *);
void ScriptHeap_Create(void);
void ScriptManager_Init(void) {
    s32 i;
    s32 j;
    sScriptManager = 0;
    for (i = 0; i < 6; i++) {
        sScriptSlots[i].f0 = 0;
        sScriptSlots[i].f4 = 1;
        sScriptSlotPtrs[i] = &sScriptSlots[i];
    }
    sScriptAsset.f0 = 0;
    sScriptAsset.f4 = 0;
    sScriptAsset.fc = 0;
    for (j = 0; j < 16; j++) {
        sPostedMessages[j].fc = 0;
        ScriptVariant_Assign(sPostedMessages[j].f10, kScriptNil);
        sMessages[j].fc = 0;
        ScriptVariant_Assign(sMessages[j].f10, kScriptNil);
    }
    ScriptHeap_Create();
}
#pragma thumb reset
