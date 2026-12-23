#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_02036788;
typedef struct { u8 pad0[4]; u8 f4; } UnkSub_02036788;
typedef struct {
    u8 pad0[0x40];
    UnkSub_02036788 *f40;
} UnkUnit_02036788;

typedef struct {
    void *vtbl;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    void *f10;
} UnkTask_02036788;

typedef struct {
    u8 pad0[0xc6c];
    u8 f[7];
} UnkWork_02036788;

typedef struct {
    u8 pad0[8];
    UnkWork_02036788 *f8;
    u8 padc[0x214 - 0xc];
    UnkTask_02036788 *f214;
    s32 f218;
    s32 f21c;
    s32 f220;
    s32 f224;
    u8 f228;
    u8 f229;
} UnkStruct_02036788;

extern u32 sPickupTypeHashGuard;
extern UnkHash_02036788 sPickupTypeHash;
extern char data_021047c8[];
extern void *data_027e0060;
extern u8 TutorialHud_vtable[];
extern void *gScreenManager;
extern u8 gUiPackageManager[];
extern char data_021078dc[];
extern u8 gUiSceneManager[];
extern void *gRenderList;

u32 NameHash_FromString(UnkHash_02036788 *, const char *);
UnkUnit_02036788 *EntityManager_FindFirstByType(void *, u32);
UnkUnit_02036788 *EntityManager_FindNextByType(void *, UnkUnit_02036788 *);
void Heap_Push(int);
void *_Znwm(u32);
u32 ScreenManager_GetLanguageSuffix(void *);
void *UiPackageManager_Load(void *, const char *, u32);
void UiPackageManager_FinishLoad(void *, void *);
BOOL UiSceneManager_LoadScene(void *, u32, int, int);
void OS_Terminate(void);
void RenderList_Add(void *, void *, int);
void Heap_Pop(void);

#pragma thumb on
static inline UnkHash_02036788 getHash(void) {
    if (!(sPickupTypeHashGuard & 1)) {
        sPickupTypeHash.v = NameHash_FromString(&sPickupTypeHash, data_021047c8);
        sPickupTypeHashGuard |= 1;
    }
    return sPickupTypeHash;
}

void MissionTutorialMode_Start(UnkStruct_02036788 *o) {
    UnkUnit_02036788 *u;
    UnkTask_02036788 *t;
    u = EntityManager_FindFirstByType(data_027e0060, getHash().v);
    while (u != NULL) {
        u->f40->f4 = 0;
        u = EntityManager_FindNextByType(data_027e0060, u);
    }
    Heap_Push(1);
    t = _Znwm(sizeof(UnkTask_02036788));
    if (t != NULL) {
        t->f4 = 1;
        t->f8 = -1;
        t->fc = -1;
        t->fe = 0;
        t->ff = 1;
        t->vtbl = TutorialHud_vtable;
        t->f10 = NULL;
    }
    o->f214 = t;
    t->f10 = UiPackageManager_Load(gUiPackageManager, data_021078dc, ScreenManager_GetLanguageSuffix(gScreenManager));
    UiPackageManager_FinishLoad(gUiPackageManager, t->f10);
    if (!UiSceneManager_LoadScene(gUiSceneManager, 0xcf9c784e, 1, 1)) {
        OS_Terminate();
    }
    RenderList_Add(gRenderList, t, 3);
    Heap_Pop();
    o->f8->f[0] = 0;
    o->f8->f[1] = 0;
    o->f8->f[2] = 0;
    o->f8->f[3] = 0;
    o->f8->f[4] = 0;
    o->f8->f[6] = 0;
    o->f8->f[5] = 0;
    o->f220 = 0;
    o->f218 = 0;
    o->f21c = 0;
    o->f228 = 0;
    o->f229 = 0;
    o->f224 = 0;
}
#pragma thumb reset
