#include <nitro/types.h>
#pragma thumb on
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; } UnkEnt_0204ba3c;
typedef struct { u8 pad[0x50]; s32 f50; s32 f54; } UnkG_0204ba3c;
extern UnkG_0204ba3c sScriptManager;
extern UnkEnt_0204ba3c sScriptAsset[1];
extern u8 gUiPackageManager[];
BOOL UiPackageManager_FinishLoad(void *, s32);
void UiPackageManager_Unload(void *, s32 *);
static inline void Clr(void *g, UnkEnt_0204ba3c *e) {
    UiPackageManager_Unload(g, &e->fc);
    e->fc = 0; e->f0 = 0; e->f4 = 0; e->f8 = 0;
}
void ScriptManager_UnloadAssets(s32 x) {
    s32 i;
    if ((x == 3 || x == sScriptManager.f50) && sScriptManager.f54 != 0) {
        if (UiPackageManager_FinishLoad(gUiPackageManager, sScriptManager.f54)) {
            for (i = 0; i < 1; i++) {
                UnkEnt_0204ba3c *e = &sScriptAsset[i];
                UiPackageManager_Unload(gUiPackageManager, &e->fc);
                e->fc = 0;
                e->f0 = 0;
                e->f4 = 0;
                e->f8 = 0;
            }
        }
    }
}
#pragma thumb reset
