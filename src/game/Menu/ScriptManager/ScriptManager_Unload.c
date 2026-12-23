#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 type;
} UnkVar_0204b5c4;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkVar_0204b5c4 f10;
} UnkEnt_0204b5c4;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8[1];
} UnkObj_0204b5c4;

extern UnkEnt_0204b5c4 sMessages[16];
extern UnkObj_0204b5c4 *sScriptSlotPtrs[6];
extern UnkVar_0204b5c4 kScriptNil;
extern void *sScriptManager;
extern u8 data_02118498[];
extern void *gResourceManager;
extern u32 data_02118484;
extern s32 data_02118490;
void ScriptVariant_Assign(void *dst, UnkVar_0204b5c4 *src);
void ScriptThread_Stop(void *, s32);
void ScriptLibrary_RemovePackage(void *, void *);
void ResourceManager_ReleaseResource(void *, u32, s32);
BOOL ResourceManager_IsPackageLoaded(void *, u32);
void ResourceManager_UnloadPackage(void *, u32);

#pragma thumb on
BOOL ScriptManager_Unload(void) {
    s32 i;
    s32 j;
    s32 k;
    for (i = 0; i < 6; i++) {
        s32 a;
        j = 0;
        a = sScriptSlotPtrs[i]->f0;
        for (; j < 6; j++) {
            s32 b = sScriptSlotPtrs[j]->f0;
            if (a == b) {
                for (k = 0; k < 16; k++) {
                    UnkEnt_0204b5c4 *e = &sMessages[k];
                    if (e->fc != 0 && e->f8 == b) {
                        e->fc = 0;
                        ScriptVariant_Assign(&e->f10, &kScriptNil);
                    }
                }
                ScriptThread_Stop(sScriptSlotPtrs[j]->f8, 0);
                sScriptSlotPtrs[j]->f0 = 0;
            }
        }
    }
    if (sScriptManager != NULL) {
        ScriptLibrary_RemovePackage(data_02118498, sScriptManager);
        ResourceManager_ReleaseResource(gResourceManager, data_02118484, data_02118490);
        if (ResourceManager_IsPackageLoaded(gResourceManager, data_02118484)) {
            ResourceManager_UnloadPackage(gResourceManager, data_02118484);
        }
        sScriptManager = NULL;
    }
    return TRUE;
}
#pragma thumb reset
