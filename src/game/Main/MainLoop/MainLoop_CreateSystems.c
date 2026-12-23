#include <nitro/types.h>

typedef struct { u32 v; } Hash_02016910;
typedef struct { u32 f0; u32 f4; void *f8; } Pool_02016910;
typedef struct { u8 pad[0x28]; void *f28; } Mgr_02016910;
typedef struct { u32 f0; u32 f4; } State_02016910;

extern void *gDebugMenu;
extern void *data_021151e8;
extern Mgr_02016910 *data_027e018c;
extern void *gPad;
extern void *gDisplay;
extern u8 data_02104150[];
extern void *gRenderList;
extern void *data_027e0060;
extern void *gResourceManager;
extern Pool_02016910 *gAssetCache;
extern void *gScreenManager;
extern void *gScreenFade;
extern void *gSaveCard;
extern void *gGameData;
extern void *gAudioManager;
extern void *gTrackTable;
extern void *gLeaderboardTimes;
extern void *gRaceResults;
extern void *gMissionResult;
extern char data_02104154[];
extern char data_0210415c[];

void FileSystem_Init(void);
void *_Znwm(u32 size);
void *DebugMenu_ctor(void *p);
void *NetManager_ctor(void *p);
void *Pad_ctor(void *p, s32 a);
void Pad_EnableTouch(void);
void *Display_ctor(void *p);
void Display_Init(void);
void OS_GetOwnerInfo(void *p);
void *NetManager_GetSession(Mgr_02016910 *m);
void NetSession_SetLocalName(void *a, void *b);
BOOL NetManager_CreateWfsShare(Mgr_02016910 *m);
void NetManager_StartClientLink(Mgr_02016910 *m);
void *NetManager_GetWfsShare(Mgr_02016910 *m);
void WfsShare_Begin(void *a, s32 b);
void *NetManager_Update(Mgr_02016910 *m);
void OS_WaitVBlankIntr(void *p);
void NetErrorScreen_Show(s32 a);
void NetLink_SetFreeRunning(void *p, s32 a);
void FS_SetCurrentDirectory(void *p);
void *RenderList_ctor(void *p);
void *EntityManager_ctor(void *p);
void Race_RegisterEntityTypes(void);
void *ResourceManager_ctor(void *p);
void *__cxa_vec_new(u32 a, s32 b, s32 c, void *d, s32 e);
void AssetCacheEntry_ctor(void);
void *ScreenManager_ctor(void *p);
void *ScreenFade_ctor(void *p);
void RenderList_Add(void *a, void *b, s32 c);
void *SaveCard_ctor(void *p, void *arg);
void *GameData_ctor(void *p, void *arg);
void GameData_ResetLicenseData(void);
void *AudioManager_ctor(void *p);
void *TrackTable_ctor(void *p);
void *RaceResults_ctor(void *p);
void *MissionResult_ctor(void *p);
u32 NameHash_FromString(Hash_02016910 *h, const char *s);
void ResourceManager_LoadPackage(void *a, Hash_02016910 h, const char *s);

#pragma thumb on

static inline BOOL IsMode2_02016910(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void MainLoop_CreateSystems(void *arg) {
    void *p;
    Pool_02016910 *pool;
    u32 tmp;
    Hash_02016910 h;

    FileSystem_Init();
    p = _Znwm(1);
    if (p != NULL) p = DebugMenu_ctor(p);
    gDebugMenu = p;
    data_021151e8 = _Znwm(1);
    p = _Znwm(0x40);
    if (p != NULL) p = NetManager_ctor(p);
    data_027e018c = p;
    p = _Znwm(0x54);
    if (p != NULL) p = Pad_ctor(p, 1);
    gPad = p;
    Pad_EnableTouch();
    p = _Znwm(0x34);
    if (p != NULL) p = Display_ctor(p);
    gDisplay = p;
    Display_Init();
    if (IsMode2_02016910()) {
        u8 buf[0x50];
        u32 limit;
        OS_GetOwnerInfo(&tmp);
        NetSession_SetLocalName(NetManager_GetSession(data_027e018c), buf);
        if (NetManager_CreateWfsShare(data_027e018c)) {
            NetManager_StartClientLink(data_027e018c);
            WfsShare_Begin(NetManager_GetWfsShare(data_027e018c), 0);
        }
        limit = *(vu32 *)0x02fffc3c + 0x4b0;
        while (((State_02016910 *)NetManager_GetWfsShare(data_027e018c))->f4 != 5) {
            OS_WaitVBlankIntr(NetManager_Update(data_027e018c));
            if (*(vu32 *)0x02fffc3c > limit) {
                NetErrorScreen_Show(0);
            }
        }
        if (data_027e018c->f28 != NULL) {
            NetLink_SetFreeRunning(data_027e018c->f28, 1);
        }
        FS_SetCurrentDirectory(data_02104150);
    }
    p = _Znwm(0x20f4);
    if (p != NULL) p = RenderList_ctor(p);
    gRenderList = p;
    p = _Znwm(0x650);
    if (p != NULL) p = EntityManager_ctor(p);
    data_027e0060 = p;
    Race_RegisterEntityTypes();
    p = _Znwm(0x404);
    if (p != NULL) p = ResourceManager_ctor(p);
    gResourceManager = p;
    pool = _Znwm(0xc);
    if (pool != NULL) {
        pool->f0 = 0;
        pool->f4 = 0x200;
        pool->f8 = __cxa_vec_new(pool->f4, 8, 0, AssetCacheEntry_ctor, 0);
    }
    gAssetCache = pool;
    p = _Znwm(0x24);
    if (p != NULL) p = ScreenManager_ctor(p);
    gScreenManager = p;
    p = _Znwm(0x24);
    if (p != NULL) p = ScreenFade_ctor(p);
    gScreenFade = p;
    RenderList_Add(gRenderList, p, 3);
    p = _Znwm(0x34c);
    if (p != NULL) p = SaveCard_ctor(p, arg);
    gSaveCard = p;
    p = _Znwm(0x1490);
    if (p != NULL) p = GameData_ctor(p, arg);
    gGameData = p;
    GameData_ResetLicenseData();
    p = _Znwm(0x8158);
    if (p != NULL) p = AudioManager_ctor(p);
    gAudioManager = p;
    p = _Znwm(0x24);
    if (p != NULL) p = TrackTable_ctor(p);
    gTrackTable = p;
    gLeaderboardTimes = _Znwm(1);
    p = _Znwm(0x368);
    if (p != NULL) p = RaceResults_ctor(p);
    gRaceResults = p;
    p = _Znwm(0x14);
    if (p != NULL) p = MissionResult_ctor(p);
    gMissionResult = p;
    h.v = NameHash_FromString(&h, data_02104154);
    ResourceManager_LoadPackage(gResourceManager, h, data_0210415c);
}

#pragma thumb reset
