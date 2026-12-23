// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Main/MainLoop.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/SceneLight.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Input/Pad.h"
#include "engine/Input/Rumble.h"
#include "engine/Memory/Heap.h"
#include "engine/Movie/Movie.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/File.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Audio/AudioManager.h"
#include "game/Entities/EntityManager.h"
#include "game/HUD/HudMinimap.h"
#include "game/Items/Pickup.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/FrontEnd.h"
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/ScriptRace.h"
#include "game/Mission/MissionResult.h"
#include "game/Network/NetErrorScreen.h"
#include "game/Network/NetLink.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/NetStatus.h"
#include "game/Network/SignalStrengthIcon.h"
#include "game/Network/WfsShare.h"
#include "game/Params/FrontEndParams.h"
#include "game/Params/RaceParams.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "game/Results/RaceResults.h"
#include "game/Save/GameData.h"
#include "game/Save/SaveCard.h"
#include "game/Track/TrackTable.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_rom.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSystem/gfd/gfd_FramePlttVramMan.h"
#include "libs/NitroSystem/gfd/gfd_FrameTexVramMan.h"
#include "libs/NitroSystem/snd/player.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct G_02016cec G_02016cec;
typedef struct Obj_02016e30 Obj_02016e30;
typedef struct Pair_02016e30 Pair_02016e30;
typedef struct Pool_02016910 Pool_02016910;
typedef struct State_02016910 State_02016910;
typedef struct Sub_02016e30 Sub_02016e30;
typedef struct UnkStruct_02030cd8_Race_Shutdown UnkStruct_02030cd8_Race_Shutdown;
typedef struct UnkStruct_0205ed90_AudioManager_UnloadGameAudio UnkStruct_0205ed90_AudioManager_UnloadGameAudio;

struct Pool_02016910 { u32 f0; u32 f4; void *f8; };

struct State_02016910 { u32 f0; u32 f4; };

struct Sub_02016e30 { u32 f0; u32 f4; u8 pad8[0x14]; };

struct Pair_02016e30 { Sub_02016e30 a; Sub_02016e30 b; };

struct Obj_02016e30 { u32 f0; u8 f4; u8 pad5[3]; Sub_02016e30 a; Sub_02016e30 b; };

struct G_02016cec {
    u8 pad0[0x648];
    u32 f648;
    u8 f64c;
};

extern "C" void _ZdlPv(void *p);
extern "C" void *_Znwm(u32 size);

#pragma thumb on

static inline BOOL IsMode2_02016910(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void MainLoop_CreateSystems(void *arg) {
    void *p;
    Pool_02016910 *pool;
    NameHash h;

    FileSystem_Init();
    p = _Znwm(1);
    if (p != NULL) p = ((void * (*)(void *))DebugMenu_ctor)(p);
    (*(void * *)&gDebugMenu) = p;
    data_021151e8 = _Znwm(1);
    p = _Znwm(0x40);
    if (p != NULL) p = ((void * (*)(void *))NetManager_ctor)(p);
    (*(NetManager * *)data_027e018c) = (NetManager *)p;
    p = _Znwm(0x54);
    if (p != NULL) p = ((void * (*)(void *, s32))Pad_ctor)(p, 1);
    (*(void * *)&gPad) = p;
    ((void (*)(void *))Pad_EnableTouch)(p);
    p = _Znwm(0x34);
    if (p != NULL) p = ((void * (*)(void *))Display_ctor)(p);
    (*(void * *)&gDisplay) = p;
    Display_Init((s32)p);
    if (IsMode2_02016910()) {
        OSOwnerInfo info;
        u32 limit;
        OS_GetOwnerInfo(&info);
        ((void (*)(void *, void *))NetSession_SetLocalName)(((void * (*)(NetManager *))NetManager_GetSession)((*(NetManager * *)data_027e018c)), info.nickName);
        if (((BOOL (*)(NetManager *))NetManager_CreateWfsShare)((*(NetManager * *)data_027e018c))) {
            ((void (*)(NetManager *))NetManager_StartClientLink)((*(NetManager * *)data_027e018c));
            ((void (*)(void *, s32))WfsShare_Begin)(((void * (*)(NetManager *))NetManager_GetWfsShare)((*(NetManager * *)data_027e018c)), 0);
        }
        limit = *(vu32 *)DSSHARED(0x02fffc3c) + 0x4b0;
        while (((State_02016910 *)((void * (*)(NetManager *))NetManager_GetWfsShare)((*(NetManager * *)data_027e018c)))->f4 != 5) {
            ((void (*)(NetManager *))NetManager_Update)((*(NetManager * *)data_027e018c));
            OS_WaitVBlankIntr();
            if (*(vu32 *)DSSHARED(0x02fffc3c) > limit) {
                NetErrorScreen_Show(0);
            }
        }
        if ((*(NetManager * *)data_027e018c)->link != NULL) {
            NetLink_SetFreeRunning((s32)(*(NetManager * *)data_027e018c)->link, 1);
        }
        FS_SetCurrentDirectory((const char *)data_02104150);
    }
    p = _Znwm(0x20f4);
    if (p != NULL) p = ((void * (*)(void *))RenderList_ctor)(p);
    (*(void * *)&gRenderList) = p;
    p = _Znwm(0x650);
    if (p != NULL) p = EntityManager_ctor((UnkStruct_0200f130 *)p);
    (*(void * *)&data_027e0060) = p;
    Race_RegisterEntityTypes();
    p = _Znwm(0x404);
    if (p != NULL) p = ((void * (*)(void *))ResourceManager_ctor)(p);
    (*(void * *)&gResourceManager) = p;
    pool = (Pool_02016910 *)_Znwm(0xc);
    if (pool != NULL) {
        pool->f0 = 0;
        pool->f4 = 0x200;
        pool->f8 = ((void * (*)(u32, s32, s32, void *, s32))__cxa_vec_new)(pool->f4, 8, 0, (void *)AssetCacheEntry_ctor, 0);
    }
    (*(Pool_02016910 * *)&gAssetCache) = pool;
    p = _Znwm(0x24);
    if (p != NULL) p = ((void * (*)(void *))ScreenManager_ctor)(p);
    (*(void * *)&gScreenManager) = p;
    p = _Znwm(0x24);
    if (p != NULL) p = ((void * (*)(void *))ScreenFade_ctor)(p);
    (*(void * *)&gScreenFade) = p;
    ((void (*)(void *, void *, s32))RenderList_Add)((*(void * *)&gRenderList), p, 3);
    p = _Znwm(0x34c);
    if (p != NULL) p = ((void * (*)(void *, void *))SaveCard_ctor)(p, arg);
    (*(void * *)&gSaveCard) = p;
    p = _Znwm(0x1490);
    if (p != NULL) p = ((void * (*)(void *, void *))GameData_ctor)(p, arg);
    (*(void * *)&gGameData) = p;
    GameData_ResetLicenseData((GameData *)p);
    p = _Znwm(0x8158);
    if (p != NULL) p = AudioManager_ctor((AudioManager *)p);
    (*(void * *)&gAudioManager) = p;
    p = _Znwm(0x24);
    if (p != NULL) p = ((void * (*)(void *))TrackTable_ctor)(p);
    (*(void * *)&gTrackTable) = p;
    (*(void * *)gLeaderboardTimes) = _Znwm(1);
    p = _Znwm(0x368);
    if (p != NULL) p = ((void * (*)(void *))RaceResults_ctor)(p);
    (*(void * *)&gRaceResults) = p;
    p = _Znwm(0x14);
    if (p != NULL) p = ((void * (*)(void *))MissionResult_ctor)(p);
    (*(void * *)&gMissionResult) = p;
    h.hash = NameHash_FromString(&h, (const s8 *)data_02104154);
    ((void (*)(void *, NameHash, const char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), h, data_0210415c);
}

#pragma thumb reset

struct VObj_02016ba8 {
    virtual void v0();
    virtual void Delete();
};

extern "C" {

}

#pragma thumb on

void MainLoop_DestroyRaceObjects(void)
{
    NameHash h1;
    NameHash h2;
    void *p;

    if ((*(VObj_02016ba8 * *)&gRace) != 0) {
        (*(VObj_02016ba8 * *)&gRace)->Delete();
    }
    (*(VObj_02016ba8 * *)&gRace) = 0;
    p = data_027e0068;
    if (p != 0) {
        ProjectilePool_dtor((ProjectilePool *)p);
        _ZdlPv(p);
    }
    data_027e0068 = 0;
    h1.hash = NameHash_FromString(&h1, (const s8 *)data_0210419c);
    ResourceManager_UnloadPackage(gResourceManager, h1);
    p = gMinimap;
    if (p != 0) {
        Minimap_dtor((u8 *)p);
        _ZdlPv(p);
    }
    gMinimap = 0;
    h2.hash = NameHash_FromString(&h2, (const s8 *)data_02104170);
    ResourceManager_UnloadPackage(gResourceManager, h2);
    p = gSceneLight;
    if (p != 0) {
        ((void (*)(void *))SceneLight_dtor)(p);
        _ZdlPv(p);
    }
    gSceneLight = 0;
    ((void (*)(void *))RaceParams_Unload)(gRaceParams);
    _ZdlPv(gRaceParams);
    gRaceParams = 0;
    if ((*(VObj_02016ba8 * *)&gSignalStrengthIcon) != 0) {
        if ((*(VObj_02016ba8 * *)&gSignalStrengthIcon) != 0) {
            (*(VObj_02016ba8 * *)&gSignalStrengthIcon)->Delete();
        }
        (*(VObj_02016ba8 * *)&gSignalStrengthIcon) = 0;
    }
}

void MainLoop_SetupFrontEndHeaps(void) {
    Heap_SetSize(1, 0x89800);
    Heap_SetSize(2, 0x12c000);
    Heap_ApplySizes();
}

void MainLoop_SetupRaceHeaps(void) {
    Heap_SetSize(1, 0x1bd000);
    Heap_SetSize(2, 0);
    Heap_ApplySizes();
}

void MainLoop_SetupBootHeaps(void) {
    Heap_SetSize(1, 0x1bd000);
    Heap_SetSize(2, 0);
    Heap_ApplySizes();
}

void MainLoop_SetNextState(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&gMainLoop) + 0x10) = p0;
    *(u8 *)((u8 *)((u8 *)&gMainLoop) + 0x2) = 1;
}

#pragma thumb reset

struct Scene_02016cec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void Set(s32 a);
};

struct Screen_02016cec {
    virtual void v0();
    virtual void v1();
    virtual void Fade(s32 a, s32 b);
    u8 pad4[0x12 - 4];
    u8 f12;
};

extern "C" {

}

#pragma thumb on

void MainLoop_LeaveState(u32 mode)
{
    void *p;

    switch (mode) {
    case 0:
    case 1:
        break;
    case 2:
        ((Scene_02016cec * (*)(void))STAudio_GetManager)()->Set(0);
        AudioManager_Update((AudioManager *)(*(void * *)&gAudioManager), 0);
        ((void (*)(void *))AudioManager_unk_0205ee54)((*(void * *)&gAudioManager));
        ((void (*)(void *))FrontEndParams_Unload)((*(void * *)&gFrontEndParams));
        _ZdlPv((*(void * *)&gFrontEndParams));
        (*(void * *)&gFrontEndParams) = 0;
        p = (*(void * *)&gFrontEnd);
        if (p != 0) {
            FrontEnd_dtor((UnkStruct_0204a2fc *)p);
            _ZdlPv(p);
        }
        (*(void * *)&gFrontEnd) = 0;
        ((void (*)(void *))ScreenManager_ExitScreen)((*(void * *)&gScreenManager));
        ((void (*)(void *))ScreenManager_ExitFrontEnd)((*(void * *)&gScreenManager));
        Display_Reset((Display *)(*(void * *)&gDisplay));
        AudioManager_UnloadGameAudio((UnkStruct_0205ed90_AudioManager_UnloadGameAudio *)(*(void * *)&gAudioManager));
        break;
    case 3:
        if ((*(NetManager * *)data_027e018c)->link != 0) {
            NetLink_SetFreeRunning((s32)(*(NetManager * *)data_027e018c)->link, 1);
        }
        AudioManager_Update((AudioManager *)(*(void * *)&gAudioManager), 0);
        AudioManager_UnloadGameAudio((UnkStruct_0205ed90_AudioManager_UnloadGameAudio *)(*(void * *)&gAudioManager));
        Race_Shutdown((UnkStruct_02030cd8_Race_Shutdown *)(*(void * *)&gRace));
        RenderList_Clear((RenderList *)(*(void * *)&gRenderList), 0);
        RenderList_Add((s32)(*(void * *)&gRenderList), (u8 *)(*(Screen_02016cec * *)&gScreenFade), 3);
        {
            G_02016cec *g = (*(G_02016cec * *)&data_027e0060);
            g->f64c = 0;
            g->f648 = 0;
        }
        MainLoop_DestroyRaceObjects();
        AssetCache_Clear((UnkStruct_02005254 *)(*(void * *)&gAssetCache));
        (*(Screen_02016cec * *)&gScreenFade)->f12 = 1;
        ((void (*)(void *, u32, u32))ScreenFade_SetLevel)((*(Screen_02016cec * *)&gScreenFade), 0x7fff, 0x1f);
        (*(Screen_02016cec * *)&gScreenFade)->Fade(1, 0);
        ((void (*)(void *))AudioManager_unk_0205ee54)((*(void * *)&gAudioManager));
        AudioManager_Update((AudioManager *)(*(void * *)&gAudioManager), 0);
        Display_Reset((Display *)(*(void * *)&gDisplay));
        break;
    }
}

static inline void SubInit_02016e30(Sub_02016e30 *s) {
    s->f0 = 0;
    s->f4 = 0;
    ((void (*)(void *))ParamFile_ctor)(s);
}

static inline BOOL IsMode2_02016e30(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void MainLoop_EnterState(s32 mode) {
    void *p;
    NameHash h2;
    NameHash h1;

    switch (mode) {
    case 0:
        break;
    case 1:
        NNS_SndPlayerStopSeqAll(0);
        MainLoop_SetupBootHeaps();
        Movie_PlayIntro();
        (*(MainLoop *)&gMainLoop).nextState = 2;
        (*(MainLoop *)&gMainLoop).changePending = 1;
        (*(MainLoop *)&gMainLoop).frontEndEntry = 1;
        (*(MainLoop *)&gMainLoop).frontEndOption = 0;
        break;
    case 2: {
        Pair_02016e30 *pair;
        if ((*(NetManager * *)data_027e018c) != NULL) {
            ((void (*)(NetManager *))NetManager_ClearEvents)((*(NetManager * *)data_027e018c));
        }
        if ((*(NetManager * *)data_027e018c)->link != NULL) {
            NetLink_SetFreeRunning((s32)(*(NetManager * *)data_027e018c)->link, 1);
        }
        MainLoop_SetupFrontEndHeaps();
        gHeapUseTemp = 1;
        ((void (*)(void *))STAudio_LoadXml)(data_021041c0);
        gHeapUseTemp = 0;
        gScreenFade->enabled = 1;
        ((void (*)(void *, s32, s32, s32))ScreenFade_FadeTo)(gScreenFade, 0x7fff, 0, 0x1000);
        Display_SetClearColor((s32)(*(void * *)&gDisplay), 0);
        Heap_Push(2);
        p = _Znwm(0x950);
        if (p != NULL) p = FrontEnd_ctor((FrontEnd *)p);
        (*(void * *)&gFrontEnd) = p;
        pair = (Pair_02016e30 *)_Znwm(0x38);
        if (pair != NULL) {
            SubInit_02016e30(&pair->a);
            SubInit_02016e30(&pair->b);
        }
        (*(Pair_02016e30 * *)&gFrontEndParams) = pair;
        FrontEndParams_Load((UnkRef_0204ad64 *)pair);
        ((void (*)(void *))ScreenManager_EnterFrontEnd)((*(void * *)&gScreenManager));
        ((void (*)(void *, s32))ScreenManager_SetScreen)((*(void * *)&gScreenManager), 0);
        Heap_Pop();
        if ((*(NetManager * *)data_027e018c)->link != NULL) {
            NetLink_SetFreeRunning((s32)(*(NetManager * *)data_027e018c)->link, 0);
        }
        break;
    }
    case 3: {
        Obj_02016e30 *obj;
        BOOL shown;
        gRaceResults->winsEnabled = 0;
        if ((*(NetManager * *)data_027e018c)->link != NULL) {
            NetLink_SetFreeRunning((s32)(*(NetManager * *)data_027e018c)->link, 1);
        }
        NetStatus_Reset();
        MainLoop_SetupRaceHeaps();
        Heap_Push(1);
        ((void (*)(void *))Display_ResetVramManagers)((*(void * *)&gDisplay));
        shown = FALSE;
        if (IsMode2_02016e30() || ((void * (*)(NetManager *))NetManager_GetWfsShare)((*(NetManager * *)data_027e018c)) != NULL) {
            FS_SetDefaultDMA(-1);
            LoadingScreen_Start();
            shown = TRUE;
        }
        if (((BOOL (*)(NetManager *))NetManager_GetLinkType)((*(NetManager * *)data_027e018c))) {
            p = _Znwm(0x14);
            if (p != NULL) p = ((void * (*)(void *))SignalStrengthIcon_ctor)(p);
            (*(void * *)&gSignalStrengthIcon) = p;
        }
        p = _Znwm(0x10);
        if (p != NULL) p = ((void * (*)(void *))SceneLight_ctor)(p);
        (*(void * *)&gSceneLight) = p;
        h1.hash = NameHash_FromString(&h1, (const s8 *)data_02104170);
        ((void (*)(void *, NameHash, const char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), h1, data_02104180);
        p = _Znwm(0x28);
        if (p != NULL) p = Minimap_ctor((UnkStruct_0200c834 *)p);
        (*(void * *)&gMinimap) = p;
        h2.hash = NameHash_FromString(&h2, (const s8 *)data_0210419c);
        ((void (*)(void *, NameHash, const char *))ResourceManager_LoadPackage)((*(void * *)&gResourceManager), h2, data_021041a8);
        p = _Znwm(0x84);
        if (p != NULL) p = ((void * (*)(void *))ProjectilePool_ctor)(p);
        (*(void * *)&data_027e0068) = p;
        p = _Znwm(0x894);
        if (p != NULL) p = ((void * (*)(void *))Race_ctor)(p);
        (*(void * *)&gRace) = p;
        obj = (Obj_02016e30 *)_Znwm(0x40);
        if (obj != NULL) {
            SubInit_02016e30(&obj->a);
            SubInit_02016e30(&obj->b);
            obj->f0 = 0;
            obj->f4 = 0;
        }
        (*(Obj_02016e30 * *)&gRaceParams) = obj;
        ((void (*)(void *))RaceParams_Load)(obj);
        ((void (*)(void *))Race_Init)((*(void * *)&gRace));
        Heap_Pop();
        NNS_GfdDumpFrmTexVramManager();
        NNS_GfdDumpFrmPlttVramManager();
        ((void (*)(void *))Display_unk_02039328)((*(void * *)&gDisplay));
        if ((*(NetManager * *)data_027e018c)->link != NULL) {
            NetLink_SetFreeRunning((s32)(*(NetManager * *)data_027e018c)->link, 0);
        }
        if (shown) {
            FS_SetDefaultDMA(2);
        }
        break;
    }
    }
    Rumble_SetPaused(0);
    ((void (*)(s32, s32, s32, s32))Heap_unk_02038008)(0, 3, 0, 0);
}

void AssetCacheEntry_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
}

#pragma thumb reset

