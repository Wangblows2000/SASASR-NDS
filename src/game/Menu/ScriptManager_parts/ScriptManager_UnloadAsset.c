#include <nitro/types.h>
#include "base.h"

typedef struct UnkEnt_0204b9c8 UnkEnt_0204b9c8;

struct UnkEnt_0204b9c8 { u32 f0; u32 f4; u32 f8; u32 fc; };

#pragma thumb on
extern UnkEnt_0204b9c8 sScriptAsset[];
extern u8 gUiPackageManager[];
u32 strlen(const char *);
u32 Hash_Lookup2(const char *, u32, u32);
BOOL UiPackageManager_FinishLoad(void *, u32);
void UiPackageManager_Unload(void *, u32 *);
static inline void Release_0204b9c8(UnkEnt_0204b9c8 *e) {
    UiPackageManager_Unload(gUiPackageManager, &e->fc);
    e->fc = 0;
    e->f0 = 0;
    e->f4 = 0;
    e->f8 = 0;
}
BOOL ScriptManager_UnloadAsset(const char *s) {
    u32 crc;
    s32 i;
    crc = Hash_Lookup2(s, strlen(s), 0x04c11db7);
    for (i = 0; i < 1; i++) {
        if (crc == sScriptAsset[i].f0 && sScriptAsset[i].fc != 0 && UiPackageManager_FinishLoad(gUiPackageManager, sScriptAsset[i].fc)) {
            Release_0204b9c8(&sScriptAsset[i]);
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
