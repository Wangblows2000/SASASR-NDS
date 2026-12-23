#include <nitro/types.h>

typedef struct { u32 v; } Hash_02016e30;
typedef struct { u8 pad0[0x28]; void *f28; } Mgr_02016e30;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    u32 f4;
    u8 pad8[8];
    u32 f10;
    u8 pad14[4];
    u32 f18;
} State_02016e30;
typedef struct { u32 f0; u32 f4; u8 pad8[0x14]; } Sub_02016e30;
typedef struct { Sub_02016e30 a; Sub_02016e30 b; } Pair_02016e30;
typedef struct { u32 f0; u8 f4; u8 pad5[3]; Sub_02016e30 a; Sub_02016e30 b; } Obj_02016e30;
typedef struct { u8 pad0[0x12]; u8 f12; } Snd_02016e30;
typedef struct { u8 pad0[0x20]; u8 f20; } Flag_02016e30;

extern Mgr_02016e30 *data_027e018c;
extern State_02016e30 gMainLoop;
extern u8 gHeapUseTemp;
extern u8 data_021041c0[];
extern Snd_02016e30 *gScreenFade;
extern void *gDisplay;
extern void *gFrontEnd;
extern Pair_02016e30 *gFrontEndParams;
extern void *gScreenManager;
extern Flag_02016e30 *gRaceResults;
extern void *gSignalStrengthIcon;
extern void *gSceneLight;
extern char data_02104170[];
extern void *gResourceManager;
extern char data_02104180[];
extern void *gMinimap;
extern char data_0210419c[];
extern char data_021041a8[];
extern void *data_027e0068;
extern void *gRace;
extern Obj_02016e30 *gRaceParams;

void NNS_SndPlayerStopSeqAll(s32 a);
void MainLoop_SetupBootHeaps(void);
void Movie_PlayIntro(void);
void NetManager_ClearEvents(Mgr_02016e30 *m);
void NetLink_SetFreeRunning(void *p, s32 a);
void MainLoop_SetupFrontEndHeaps(void);
void STAudio_LoadXml(void *p);
void ScreenFade_FadeTo(void *p, s32 a, s32 b, s32 c);
void Display_SetClearColor(void *p, s32 a);
void Heap_Push(s32 a);
void *_Znwm(u32 size);
void *FrontEnd_ctor(void *p);
void ParamFile_ctor(void *p);
void FrontEndParams_Load(void *p);
void ScreenManager_EnterFrontEnd(void *p);
void ScreenManager_SetScreen(void *p, s32 a);
void Heap_Pop(void);
void NetStatus_Reset(void);
void MainLoop_SetupRaceHeaps(void);
void Display_ResetVramManagers(void *p);
void *NetManager_GetWfsShare(Mgr_02016e30 *m);
void FS_SetDefaultDMA(s32 a);
void LoadingScreen_Start(void);
BOOL NetManager_GetLinkType(Mgr_02016e30 *m);
void *SignalStrengthIcon_ctor(void *p);
void *SceneLight_ctor(void *p);
u32 NameHash_FromString(Hash_02016e30 *h, const char *s);
void ResourceManager_LoadPackage(void *a, Hash_02016e30 h, const char *s);
void *Minimap_ctor(void *p);
void *ProjectilePool_ctor(void *p);
void *Race_ctor(void *p);
void RaceParams_Load(void *p);
void Race_Init(void *p);
void NNS_GfdDumpFrmTexVramManager(void);
void NNS_GfdDumpFrmPlttVramManager(void);
void Display_unk_02039328(void *p);
void Rumble_SetPaused(s32 a);
void Heap_unk_02038008(s32 a, s32 b, s32 c, s32 d);

#pragma thumb on

static inline void SubInit_02016e30(Sub_02016e30 *s) {
    s->f0 = 0;
    s->f4 = 0;
    ParamFile_ctor(s);
}

static inline BOOL IsMode2_02016e30(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void MainLoop_EnterState(s32 mode) {
    void *p;
    Hash_02016e30 h2;
    Hash_02016e30 h1;

    switch (mode) {
    case 0:
        break;
    case 1:
        NNS_SndPlayerStopSeqAll(0);
        MainLoop_SetupBootHeaps();
        Movie_PlayIntro();
        gMainLoop.f10 = 2;
        gMainLoop.f2 = 1;
        gMainLoop.f4 = 1;
        gMainLoop.f18 = 0;
        break;
    case 2: {
        Pair_02016e30 *pair;
        if (data_027e018c != NULL) {
            NetManager_ClearEvents(data_027e018c);
        }
        if (data_027e018c->f28 != NULL) {
            NetLink_SetFreeRunning(data_027e018c->f28, 1);
        }
        MainLoop_SetupFrontEndHeaps();
        gHeapUseTemp = 1;
        STAudio_LoadXml(data_021041c0);
        gHeapUseTemp = 0;
        gScreenFade->f12 = 1;
        ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x1000);
        Display_SetClearColor(gDisplay, 0);
        Heap_Push(2);
        p = _Znwm(0x950);
        if (p != NULL) p = FrontEnd_ctor(p);
        gFrontEnd = p;
        pair = _Znwm(0x38);
        if (pair != NULL) {
            SubInit_02016e30(&pair->a);
            SubInit_02016e30(&pair->b);
        }
        gFrontEndParams = pair;
        FrontEndParams_Load(pair);
        ScreenManager_EnterFrontEnd(gScreenManager);
        ScreenManager_SetScreen(gScreenManager, 0);
        Heap_Pop();
        if (data_027e018c->f28 != NULL) {
            NetLink_SetFreeRunning(data_027e018c->f28, 0);
        }
        break;
    }
    case 3: {
        Obj_02016e30 *obj;
        BOOL shown;
        gRaceResults->f20 = 0;
        if (data_027e018c->f28 != NULL) {
            NetLink_SetFreeRunning(data_027e018c->f28, 1);
        }
        NetStatus_Reset();
        MainLoop_SetupRaceHeaps();
        Heap_Push(1);
        Display_ResetVramManagers(gDisplay);
        shown = FALSE;
        if (IsMode2_02016e30() || NetManager_GetWfsShare(data_027e018c) != NULL) {
            FS_SetDefaultDMA(-1);
            LoadingScreen_Start();
            shown = TRUE;
        }
        if (NetManager_GetLinkType(data_027e018c)) {
            p = _Znwm(0x14);
            if (p != NULL) p = SignalStrengthIcon_ctor(p);
            gSignalStrengthIcon = p;
        }
        p = _Znwm(0x10);
        if (p != NULL) p = SceneLight_ctor(p);
        gSceneLight = p;
        h1.v = NameHash_FromString(&h1, data_02104170);
        ResourceManager_LoadPackage(gResourceManager, h1, data_02104180);
        p = _Znwm(0x28);
        if (p != NULL) p = Minimap_ctor(p);
        gMinimap = p;
        h2.v = NameHash_FromString(&h2, data_0210419c);
        ResourceManager_LoadPackage(gResourceManager, h2, data_021041a8);
        p = _Znwm(0x84);
        if (p != NULL) p = ProjectilePool_ctor(p);
        data_027e0068 = p;
        p = _Znwm(0x894);
        if (p != NULL) p = Race_ctor(p);
        gRace = p;
        obj = _Znwm(0x40);
        if (obj != NULL) {
            SubInit_02016e30(&obj->a);
            SubInit_02016e30(&obj->b);
            obj->f0 = 0;
            obj->f4 = 0;
        }
        gRaceParams = obj;
        RaceParams_Load(obj);
        Race_Init(gRace);
        Heap_Pop();
        NNS_GfdDumpFrmTexVramManager();
        NNS_GfdDumpFrmPlttVramManager();
        Display_unk_02039328(gDisplay);
        if (data_027e018c->f28 != NULL) {
            NetLink_SetFreeRunning(data_027e018c->f28, 0);
        }
        if (shown) {
            FS_SetDefaultDMA(2);
        }
        break;
    }
    }
    Rumble_SetPaused(0);
    Heap_unk_02038008(0, 3, 0, 0);
}

#pragma thumb reset
