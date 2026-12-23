#include <nitro/types.h>

typedef struct {
    const char *names[8];
} NameTable_0203b304;

typedef struct {
    u8 pad0[0x14];
    u8 index;     /* 0x14 */
    u8 pad15[3];
    void *f18;    /* 0x18 */
} UnkStruct_0203b304;

extern NameTable_0203b304 kLanguageSuffixes;
extern u8 gUiPackageManager[];
extern char data_02107ca8[];
extern char data_02107cd8[];
extern void *sCommonText;
extern u8 gUiSceneManager[];

void Heap_Push(s32 id);
void Heap_Pop(void);
void *UiPackageManager_Load(void *mgr, const char *dir, const char *name);
void UiPackageManager_FinishLoad(void *mgr, void *res);
BOOL UiSceneManager_LoadScene(void *p, u32 key, s32 a, s32 b);
void UiSceneManager_HideObject(void *p, u32 key, s32 a);

#pragma thumb on


void ScreenManager_LoadGlobalUi(UnkStruct_0203b304 *p)
{
    Heap_Push(2);
    {
        NameTable_0203b304 t = kLanguageSuffixes;
        sCommonText = UiPackageManager_Load(gUiPackageManager, data_02107ca8, t.names[p->index]);
    }
    UiPackageManager_FinishLoad(gUiPackageManager, sCommonText);
    UiSceneManager_LoadScene(gUiSceneManager, 0xdf93125b, 1, 0);
    {
        NameTable_0203b304 t = kLanguageSuffixes;
        p->f18 = UiPackageManager_Load(gUiPackageManager, data_02107cd8, t.names[p->index]);
    }
    UiPackageManager_FinishLoad(gUiPackageManager, p->f18);
    UiSceneManager_LoadScene(gUiSceneManager, 0x39a9538d, 1, 0);
    UiSceneManager_LoadScene(gUiSceneManager, 0x887d7512, 1, 1);
    UiSceneManager_HideObject(gUiSceneManager, 0x38be4a20, 1);
    UiSceneManager_HideObject(gUiSceneManager, 0x8aaa2149, 1);
    Heap_Pop();
}

#pragma thumb reset
