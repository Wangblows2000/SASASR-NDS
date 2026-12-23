#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkEnt_0204b8f4;

extern UnkEnt_0204b8f4 sScriptAsset[1];
extern UnkEnt_0204b8f4 data_021184cc[1];
extern UnkEnt_0204b8f4 data_021184d0[1];
extern UnkEnt_0204b8f4 data_021184d4[1];
extern u8 gUiPackageManager[];
extern void *gScreenManager;
u32 strlen(const char *s);
u32 Hash_Lookup2(const char *s, u32 len, u32 poly);
BOOL UiPackageManager_FinishLoad(void *, s32);
void UiPackageManager_Unload(void *, s32 *);
void Heap_Reset(s32);
void Heap_Push(s32);
void Heap_Pop(void);
s32 ScreenManager_GetLanguageSuffix(void *);
s32 UiPackageManager_Load(void *, const char *, s32);

#pragma thumb on
BOOL ScriptManager_LoadAsset(const char *name, s32 mode) {
    u32 h = Hash_Lookup2(name, strlen(name), 0x04c11db7);
    s32 i;
    if (mode == 1) {
        UnkEnt_0204b8f4 *e = sScriptAsset;
        if (e->f8 == 1 && e->fc != 0 && UiPackageManager_FinishLoad(gUiPackageManager, e->fc)) {
            UiPackageManager_Unload(gUiPackageManager, &e->fc);
            e->fc = 0;
            e->f0 = 0;
            e->f4 = 0;
            e->f8 = 0;
        }
        Heap_Reset(1);
    }
    for (i = 0; i < 1; i++) {
        if (h == sScriptAsset[i].f0) {
            return FALSE;
        }
    }
    for (i = 0; i < 1; i++) {
        if (sScriptAsset[i].f0 == 0) {
            Heap_Push(mode);
            sScriptAsset[i].f0 = h;
            data_021184cc[i].f0 = 0;
            data_021184d0[i].f0 = mode;
            data_021184d4[i].f0 = UiPackageManager_Load(gUiPackageManager, name, ScreenManager_GetLanguageSuffix(gScreenManager));
            UiPackageManager_FinishLoad(gUiPackageManager, data_021184d4[i].f0);
            data_021184cc[i].f0 = 1;
            Heap_Pop();
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
