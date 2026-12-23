// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

struct Vec_02030384 {
    fx32 x, y, z;
    Vec_02030384() {}
    Vec_02030384(fx32 a, fx32 b, fx32 c) { x = a; y = b; z = c; }
    void operator=(const Vec_02030384 &v) { x = v.x; y = v.y; z = v.z; }
};

struct Mtx33_02030384 {
    fx32 m[9];
};

/* Per-mode race rules object (vtable owner of f60). */
struct Rules_02030384 {
    virtual void v0();
    virtual void v1();
    virtual void Init();
    virtual void PostLoad();
    virtual void Start();
};

/* Allocation views used while constructing the rules object. */
struct RulesMem_02030384 {
    const void *vt;
};

struct Snd_02030384 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(u16 a);
    virtual void v19();
    virtual void v1a(u32 a);
    virtual void v1b();
    virtual void v1c(s32 a);
};

struct Model_02030384 {
    u8 pad0[0x20];
    Vec_02030384 *pos;
    Mtx33_02030384 *rot;
    Vec_02030384 *scale;
    u8 pad2c[0x2f - 0x2c];
    u8 f2f;
    u8 pad30[0x5c - 0x30];
    BOOL (*f5c)(void);
    s32 f60;
    s32 (*f64)(void);
    s32 f68;
    void SetVisible(BOOL (*f)(void), s32 a) { f5c = f; f60 = a; }
    void SetColor(s32 (*f)(void), s32 a) { f64 = f; f68 = a; }
    void SetTransform(Vec_02030384 *p, Mtx33_02030384 *r, Vec_02030384 *s) { pos = p; rot = r; scale = s; }
};

struct CamSt_02030384 {
    u8 pad0[9];
    u8 f9;
    u8 padA[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct Cam_02030384 {
    u8 pad0[4];
    CamSt_02030384 *f4;
};

struct Racer_02030384 {
    u8 pad0[0x83c];
    s32 f83c;
};

struct Names_02030384 {
    u8 pad0[0x60];
    u16 racer[20];
    u16 track[1];
};

struct Grid_02030384 {
    u8 pad0[0x58];
    s32 f58[8];
    s32 f78[8];
    s32 f98[8];
};

struct Config_02030384 {
    u8 pad0[0x174];
    Names_02030384 names;
    u8 pad1[0xacc - 0x174 - sizeof(Names_02030384)];
    u8 padacc[0xb08 - 0xacc];
    u32 fb08;
    s32 fb0c;
    u8 padb10[0xb18 - 0xb10];
    s32 fb18;
    s32 fb1c;
    u8 padb20[4];
    s32 fb24[8];
    s32 fb44[8];
    s32 fb64[8];
    s32 fb84;
    s32 fb88;
    s32 fb8c;
    s32 fb90;
    u8 padb94[0xbcd - 0xb94];
    u8 fbcd;
    u8 padbce;
    u8 fbcf;
    u8 padbd0[2];
    u8 fbd2;
    u8 padbd3[5];
    s32 fbd8;
};

struct Event_02030384 {
    u8 pad0[0x18];
    s32 type;
    s32 f1c;
    u8 pad20[4];
    u8 f24;
    u8 pad25[3];
};

struct Events_02030384 {
    s32 cur;
    u8 pad4[8];
    Event_02030384 *tab;
};

struct Track_02030384 {
    u8 pad0[0x50];
    u32 f50;
};

struct Light_02030384 {
    u8 pad0[0xe];
    u16 fe;
};

struct RacerParams_02030384 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    RacerParams_02030384() { f0 = 0; f4 = 0; f8 = 0; fc = 0; f10 = 0; }
};

struct LoadParams_02030384 {
    UnkStruct_Handle4 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u8 f14;
    s32 f18;
    LoadParams_02030384() { *(s32 *)&f0 = -1; f8 = 0; fc = 0; f10 = 1; f14 = 0; f18 = 0; }
};

struct Scene_02030384 {
    u8 pad0[4];
    Model_02030384 *f4;
    u8 pad8[4];
    Vec_02030384 fc;
    Mtx33_02030384 f18;
    Vec_02030384 f3c;
    Cam_02030384 *f48;
    void *f4c;
    void *f50;
    void *f54;
    void *f58;
    void *f5c;
    Rules_02030384 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    s32 f778;
    s32 f77c;
    s32 f780;
    u8 f784;
    u8 f785;
    u8 pad786[2];
    s32 f788;
    u8 f78c;
    u8 f78d;
    u8 pad78e[0x794 - 0x78e];
    u8 f794;
    u8 pad795[0x79c - 0x795];
    u32 f79c;
    s32 f7a0;
    u8 pad7a4[4];
    s32 f7a8;
    u8 pad7ac[0x7c4 - 0x7ac];
    s32 f7c4;
    u8 f7c8;
    u8 pad7c9[3];
    s32 f7cc;
};

extern "C" {
extern Track_02030384 *gTrack;
extern Config_02030384 *gGameData;
extern void *data_027e0060;
extern Racer_02030384 *gRacers[];
extern Events_02030384 *gTrackTable;
extern void *data_027e018c;
extern void *gRenderList;
extern Scene_02030384 *gRace;
extern u8 RaceMode_vtable[];
extern u8 TimeTrialMode_vtable[];
extern u8 NetRaceMode_vtable[];
extern char data_02106d5c[];
extern char data_02106d64[];
extern char data_02106d6c[];
extern char data_02106d74[];
extern void *gResourceManager;
extern void *gAssetCache;
extern const Mtx33_02030384 kMtx33Identity;
extern Light_02030384 *gSceneLight;
extern void *sWeatherParticles;
extern void *gAudioManager;

void EntityShadow_LoadResources(void);
void *_Znwm(u32 size);
void *MissionRaceMode_ctor(void *);
void *MissionEliminatorMode_ctor(void *);
void *MissionTimedGatesMode_ctor(void *);
void *MissionGatesMode_ctor(void *);
void *MissionDriftMode_ctor(void *);
void *MissionCollectMode_ctor(void *);
void *MissionAvoidMode_ctor(void *);
void *MissionAirTargetMode_ctor(void *);
void *MissionBattleMode_ctor(void *);
void *MissionHitContestMode_ctor(void *);
void *NetMode_ctor(void *);
void *NetEliminatorMode_ctor(void *);
void *NetBattleMode_ctor(void *);
void *MissionTutorialMode_ctor(void *);
Track_02030384 *TrackTable_LoadTrackByName(Events_02030384 *t, s32 id);
void SaveData_IncrementU16(void *names, u16 *id);
Track_02030384 *TrackTable_LoadTrack(Events_02030384 *t, u32 a, u32 b);
void *PauseMenu_ctor(void *);
s32 NetManager_GetLinkType(void *);
void *NetErrorMenu_ctor(void *);
void *Hud_ctor(void *);
void *ResultsPanel_ctor(void *);
void *MissionEndMessages_ctor(void *);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
Racer_02030384 *EntityManager_CreateEntity(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, RacerParams_02030384 *p);
void RaceResults_SetupRacers(void *, s32 n);
extern void *gRaceResults;
void Hud_SetRacer(void *, Racer_02030384 *);
void Racer_SetMinimapType(Racer_02030384 *, s32);
s32 NetManager_GetClientLink(void *);
s32 NetManager_GetHostLink(void *);
void *NetManager_GetSession(void *);
void NetSession_SetState(void *, s32);
void Hud_StartCountdown(void *);
void Racer_SetEngineSoundOn(Racer_02030384 *, s32);
void Hud_AddElement(void *, u32, s32);
Cam_02030384 *CameraManager_ctor(void *);
void CameraManager_SetTarget(Cam_02030384 *, Racer_02030384 *);
BOOL ResourceManager_HasResource(void *, UnkStruct_Handle4, UnkStruct_Handle4);
void *ModelData_Load(UnkStruct_Handle4 a, const char *b, u32 c, UnkStruct_Handle4 d, u8 e, u8 f);
Model_02030384 *Model_Create(void *res, ...);
void RenderList_Add(void *, void *, s32);
void AssetCache_Release(void *, void *);
BOOL Race_BeginSkydomeDraw(void);
s32 Race_EndSkydomeDraw(void);
void EntityManager_LoadEntities(void *g, UnkStruct_Handle4 a, UnkStruct_Handle4 b, void *cb, s32 group);
void Racer_PlaceAtStartPoint(Racer_02030384 *);
void SceneLight_Set(Light_02030384 *, const Vec_02030384 *, u16);
void Racer_InitSounds(Racer_02030384 *);
void Track_FinishPath(Track_02030384 *);
void CameraManager_SetCamera(Cam_02030384 *, s32, s32);
void CameraManager_ResetCurrent(Cam_02030384 *);
void Hud_HideScreen(void *, s32);
void Hud_ShowContinuePrompt(void *);
void Hud_Enter(void *);
void Hud_EnableElements(void *);
void *WeatherParticles_ctor(void *);
void Race_OnNetStateChanged(void *, void *);
void Race_OnNetMessage(void *, void *);
void NetSession_SetStateCallback(void *, s32, void (*)(void *, void *));
void NetSession_SetMessageCallback(void *, s32, void (*)(void *, void *));
s32 NetManager_GetWfsShare(void *);
void AudioManager_PlayMusic(void *, u32);
Snd_02030384 *STAudio_GetManager(void);
void Track_PlayIntroMusic(Track_02030384 *);
}

#pragma thumb on

static inline UnkStruct_Handle4 Hash(const char *s)
{
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void)
{
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline void *New(u32 size, void *(*ctor)(void *))
{
    void *p = _Znwm(size);
    if (p != NULL) {
        p = ctor(p);
    }
    return p;
}

static inline void *NewRaw(u32 size, const void *vt)
{
    RulesMem_02030384 *p = (RulesMem_02030384 *)_Znwm(size);
    if (p != NULL) {
        p->vt = vt;
    }
    return p;
}

static inline void *NewBase239a0(const void *vt)
{
    RulesMem_02030384 *p = (RulesMem_02030384 *)_Znwm(0x14);
    if (p != NULL) {
        NetMode_ctor(p);
        p->vt = vt;
    }
    return p;
}

static inline BOOL IsMode2(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

static inline void UseTrackName(Names_02030384 *n, s32 i)
{
    SaveData_IncrementU16(n, &n->track[i]);
}

static inline void UseRacerName(Names_02030384 *n, s32 i)
{
    SaveData_IncrementU16(n, &n->racer[i]);
}


/* Reads the config pointer through an integer address. The plain global gives
 * the same instructions here, but CW then keeps &data_027e018c instead of
 * &gTrack in r6 from the function entry. */
static inline Config_02030384 *Config(void)
{
    return *(Config_02030384 **)((u32)&gGameData);
}

static inline Event_02030384 *CurEvent(void)
{
    return &gTrackTable->tab[gTrackTable->cur];
}

static inline void SetVec(s32 *v, fx32 s)
{
    v[0] = s;
    v[1] = s;
    v[2] = s;
}

extern "C" void Race_Init(Scene_02030384 *o)
{
    s32 i;
    BOOL ok;
    Racer_02030384 *found;

    EntityShadow_LoadResources();
    o->f7a8 = 0;
    o->f7c4 = 0;
    o->f7c8 = 0;
    o->f7cc = 0;
    gGameData->fbcd = 1;
    switch (gGameData->fb08) {
    case 0:
    default:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)NewRaw(0x10, RaceMode_vtable);
        break;
    case 1:
        gGameData->fbcd = 0;
        gGameData->fb18 = 0;
        gGameData->fb1c = 0;
        o->f60 = (Rules_02030384 *)NewRaw(0xc, TimeTrialMode_vtable);
        break;
    case 2:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x214, MissionRaceMode_ctor);
        break;
    case 3:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x218, MissionEliminatorMode_ctor);
        break;
    case 4:
        o->f60 = (Rules_02030384 *)New(0x214, MissionTimedGatesMode_ctor);
        break;
    case 5:
        o->f60 = (Rules_02030384 *)New(0x230, MissionGatesMode_ctor);
        break;
    case 6:
        o->f60 = (Rules_02030384 *)New(0x214, MissionDriftMode_ctor);
        break;
    case 7:
        gGameData->fbcd = 0;
        o->f60 = (Rules_02030384 *)New(0x21c, MissionCollectMode_ctor);
        break;
    case 8:
        o->f60 = (Rules_02030384 *)New(0x214, MissionAvoidMode_ctor);
        break;
    case 9:
        o->f60 = (Rules_02030384 *)New(0x25c, MissionAirTargetMode_ctor);
        break;
    case 10:
        o->f60 = (Rules_02030384 *)New(0x234, MissionBattleMode_ctor);
        break;
    case 11:
        o->f60 = (Rules_02030384 *)New(0x220, MissionHitContestMode_ctor);
        break;
    case 15:
        o->f60 = (Rules_02030384 *)NewBase239a0(NetRaceMode_vtable);
        break;
    case 12:
        o->f60 = (Rules_02030384 *)NewBase239a0(NetRaceMode_vtable);
        break;
    case 13:
        o->f60 = (Rules_02030384 *)New(0x14, NetEliminatorMode_ctor);
        break;
    case 14:
        o->f60 = (Rules_02030384 *)New(0x34, NetBattleMode_ctor);
        break;
    case 16:
        o->f60 = (Rules_02030384 *)New(0x22c, MissionTutorialMode_ctor);
        break;
    }
    o->f60->Init();
    if (gGameData->fb84 != 0) {
        gTrack = TrackTable_LoadTrackByName(gTrackTable, gGameData->fb84);
        UseTrackName(&gGameData->names, gGameData->fbd8);
    } else {
        gTrack = TrackTable_LoadTrack(gTrackTable, gGameData->fb88, gGameData->fb8c);
    }
    {
    RacerParams_02030384 rp;
    o->f50 = New(0x3c, PauseMenu_ctor);
    o->f78c = 0;
    o->f78d = 1;
    o->f794 = NetManager_GetLinkType(data_027e018c) ? FALSE : TRUE;
    o->f54 = NetManager_GetLinkType(data_027e018c) == 0 ? NULL : New(0x44, NetErrorMenu_ctor);
    o->f4c = New(0x120, Hud_ctor);
    o->f58 = New(0xb4, ResultsPanel_ctor);
    o->f5c = New(8, MissionEndMessages_ctor);
    o->f774 = gGameData->fb0c;
    o->f778 = gGameData->fb08;
    for (i = 0; i < o->f774; i++) {
        rp.f0 = Config()->fb24[i];
        if (rp.f0 == 2) {
            Config()->fbcf = 0;
        }
        {
            Grid_02030384 *gr = (Grid_02030384 *)&gGameData->padacc;
            rp.f4 = gr->f78[i];
            rp.f8 = i;
            rp.fc = gr->f98[i];
        }
        if (gGameData->fb08 == 1) {
            rp.f10 = 1;
        }
        gRacers[i] = EntityManager_CreateEntity(data_027e0060, Hash(data_02106d5c), None(), &rp);
    }
    }
    RaceResults_SetupRacers(gRaceResults, o->f774);
    found = 0;
    ok = FALSE;
    for (i = 0; i < o->f774; i++) {
        if (gGameData->fb24[i] == 0) {
            /* volatile: the id is loaded before the names pointer is built */
            s32 id = *(volatile s32 *)&gRacers[i]->f83c;
            UseRacerName(&gGameData->names, id);
            found = gRacers[i];
            Hud_SetRacer(o->f4c, found);
            ok = TRUE;
            break;
        }
    }
    if (!ok) {
        i = 0;
        Hud_SetRacer(o->f4c, gRacers[0]);
        Racer_SetMinimapType(gRacers[0], 1);
    }
    o->f77c = 1;
    o->f784 = gGameData->fbcf;
    if (o->f784 == 0) {
        if (NetManager_GetLinkType(data_027e018c)) {
            o->f77c = 0;
            if (NetManager_GetClientLink(data_027e018c) || NetManager_GetHostLink(data_027e018c)) {
                NetSession_SetState(NetManager_GetSession(data_027e018c), 0xc9);
                o->f7a0 = 0;
            } else {
                NetSession_SetState(NetManager_GetSession(data_027e018c), 0xca);
            }
        } else {
            s32 j;
            Hud_StartCountdown(o->f4c);
            o->f77c = 1;
            for (j = 0; j < gRace->f774; j++) {
                Racer_SetEngineSoundOn(gRacers[j], 1);
            }
        }
    }
    o->f780 = 0xb4;
    o->f785 = 0;
    Hud_AddElement(o->f4c, 10, 0);
    Hud_AddElement(o->f4c, 12, 0);
    o->f60->PostLoad();
    Hud_AddElement(o->f4c, 8, 0);
    o->f48 = (Cam_02030384 *)New(0x8c, (void *(*)(void *))CameraManager_ctor);
    CameraManager_SetTarget(o->f48, gRacers[i]);
    {
        LoadParams_02030384 lp;
        BOOL sky = FALSE;
        if (ResourceManager_HasResource(gResourceManager, Hash(data_02106d6c), Hash(data_02106d64)) && !gGameData->fbd2) {
            sky = TRUE;
        }
        if (sky) {
            void *res = ModelData_Load(Hash(data_02106d6c), data_02106d64, 0, None(), 0, 0);
            o->f4 = Model_Create(res);
            RenderList_Add(gRenderList, o->f4, 0);
            if (res != NULL) {
                AssetCache_Release(gAssetCache, res);
            }
            o->f4->SetVisible(Race_BeginSkydomeDraw, 0);
            o->f4->SetColor(Race_EndSkydomeDraw, 0);
            o->f4->f2f = 0;
            o->f18 = kMtx33Identity;
            o->fc.x = 0;
            o->fc.y = 0;
            o->fc.z = 0;
            if (CurEvent()->type == 4) {
                Vec_02030384 v;
                SetVec((s32 *)&v, 0x24e000);
                o->f3c = v;
            } else {
                Vec_02030384 v;
                SetVec((s32 *)&v, 0x258000);
                o->f3c = v;
            }
            o->f4->SetTransform(&o->fc, &o->f18, &o->f3c);
        } else {
            o->f4 = 0;
        }
    }
    {
        Config_02030384 *cfg = gGameData;
        if (!cfg->fbd2) {
            EntityManager_LoadEntities(data_027e0060, Hash(data_02106d6c), Hash(data_02106d74), 0, cfg->fb90);
        }
    }
    if (CurEvent()->f24) {
        s32 j;
        for (j = 0; j < o->f774; j++) {
            Racer_PlaceAtStartPoint(gRacers[j]);
        }
    }
    {
        Vec_02030384 dir;
        gSceneLight->fe = 0x3e34;
        dir.x = 0x1000;
        dir.y = -0x1000;
        dir.z = 0;
        SceneLight_Set(gSceneLight, &dir, 0x7fff);
    }
    if (found != NULL) {
        Racer_InitSounds(found);
    }
    Track_FinishPath(gTrack);
    if (o->f77c == 1) {
        if (o->f784) {
        CamSt_02030384 *st;
        CameraManager_SetCamera(o->f48, 1, 0);
        st = o->f48->f4;
        st->f9 = 1;
        st->f10 = 0;
        st->f18 = 0;
        st->f1c = -1;
        CameraManager_ResetCurrent(o->f48);
        Hud_HideScreen(gRace->f4c, 0);
        Hud_ShowContinuePrompt(gRace->f4c);
        } else {
            CameraManager_SetCamera(o->f48, 0, 0);
        }
    } else {
        CameraManager_SetCamera(o->f48, 0, 0);
    }
    o->f788 = 0x1e;
    {
        Event_02030384 *ev = CurEvent();
        if (((ev->type == 1 && ev->f1c != 2) || ev->type == 7) && !gGameData->fbd2) {
            sWeatherParticles = New(0x1dc, WeatherParticles_ctor);
            RenderList_Add(gRenderList, sWeatherParticles, 2);
        }
    }
    o->f60->Start();
    NetSession_SetStateCallback(NetManager_GetSession(data_027e018c), 0, Race_OnNetStateChanged);
    NetSession_SetMessageCallback(NetManager_GetSession(data_027e018c), 0, Race_OnNetMessage);
    if (IsMode2() || NetManager_GetWfsShare(data_027e018c)) {
        AudioManager_PlayMusic(gAudioManager, gTrack->f50);
        STAudio_GetManager()->v1c(1);
    } else {
        switch (NetManager_GetLinkType(data_027e018c)) {
        case 0:
            Track_PlayIntroMusic(gTrack);
            break;
        case 1:
        case 2:
            break;
        case 3:
            STAudio_GetManager()->v18(gTrack->f50);
            STAudio_GetManager()->v1a(0x46);
            break;
        }
    }
    if (NetManager_GetLinkType(data_027e018c) && o->f77c == 0) {
        o->f79c = *(u32 *)0x02fffc3c;
    }
    if (!IsMode2() && !NetManager_GetWfsShare(data_027e018c)) {
        Hud_Enter(gRace->f4c);
        Hud_EnableElements(gRace->f4c);
    }
}

#pragma thumb reset
