// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Snd_020316f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void SetBgm(u16);
    virtual void v25();
    virtual void Fade(s32);
    virtual void v27();
    virtual void Stop(s32);
};

struct Obj60_020316f4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void Run();
    virtual void v06();
    virtual void Finish();
};

struct Anim_020316f4 {
    u8 pad0[8];
    u8 b8;
    u8 b9;
    u8 pada[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct Model_020316f4 {
    u8 pad0[4];
    Anim_020316f4 *f4;
    u8 pad8[0x18 - 8];
    Anim_020316f4 *f18;
    u8 pad1c[4];
    s32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
    s32 f30;
};

struct F50_020316f4 {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
};

struct Racer_020316f4 {
    u8 pad0[0x834];
    s32 f834;
};

struct Timer_020316f4 {
    u32 dur;
    u8 flag;
    u8 pad[3];
    u32 end;
};

struct Obj_020316f4 {
    u8 pad0[0x48];
    Model_020316f4 *f48;
    void *f4c;
    F50_020316f4 *f50;
    u8 pad54[0x60 - 0x54];
    Obj60_020316f4 *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
    s32 f780;
    u8 b784;
    u8 pad785[0x788 - 0x785];
    s32 f788;
    u8 b78c;
    u8 pad78d;
    u8 b78e;
    u8 pad78f[0x794 - 0x78f];
    u8 b794;
    u8 pad795[0x798 - 0x795];
    u32 f798;
    u32 f79c;
    u32 f7a0;
    u8 b7a4;
    u8 pad7a5[0x7a8 - 0x7a5];
    s32 f7a8;
    u8 pad7ac[0x7b0 - 0x7ac];
    s32 f7b0;
    u8 pad7b4[0x7c4 - 0x7b4];
    Timer_020316f4 timer;
};

struct Ent94_020316f4 {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0x28 - 0x1c];
};

struct G94_020316f4 {
    s32 cur;
    u8 pad4[8];
    Ent94_020316f4 *tab;
};

struct G1c4_020316f4 {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 pad12[0x1c - 0x12];
    s32 f1c;
};

struct G64_020316f4 {
    u8 pad0[0x174];
    u8 a174[0x5c];
    u8 a1d0[0xbce - 0x1d0];
    u8 bbce;
};

struct G18_020316f4 {
    s32 f0;
};

struct Rand_020316f4 {
    u64 x;
    u64 mul;
    u64 add;
};

struct Vec_020316f4 {
    s32 x, y, z;
};

extern "C" {

extern void *data_027e018c;
extern G94_020316f4 *gTrackTable;
extern Rand_020316f4 gRandom;
extern G1c4_020316f4 *gScreenFade;
extern Obj_020316f4 *gRace;
extern void *gTrack;
extern void *gAudioManager;
extern Racer_020316f4 *gRacers[];
extern G18_020316f4 *gPad;
extern void *gDebugMenu;
extern G64_020316f4 *gGameData;

void Hud_SetUiVisible(void *, s32);
void ScreenFade_SetLevel(void *, u32, s32);
void ScreenFade_FadeTo(void *, u32, s32, s32);
void STAudio_Play(u32, s32, s32);
void CameraManager_Update(Model_020316f4 *);
void *NetManager_GetSession(void *);
s32 NetSession_GetState(void *);
BOOL NetSession_IsPlayerActive(void *, s32);
s32 NetSession_GetPlayerState(void *, s32);
BOOL Hud_HideStatusMessage(void *);
BOOL NetManager_GetWfsShare(void *);
void *NetManager_GetHostLink(void *);
void WirelessHostLink_RequestSetMpFrequency(void *, s32);
s32 NetSession_GetAverageRoundTrip(void *);
void NetSession_SetState(void *, s32);
void LoadingScreen_Stop(void);
Snd_020316f4 *STAudio_GetManager(void);
s32 GX_GetSizeOfSubBG(void);
s32 GX_GetSizeOfSubOBJ(void);
void BgVram_Init(s32, s32);
void ObjVram_Init(s32, s32);
void Hud_Enter(void *);
void Hud_EnableElements(void *);
void AudioManager_PlayMusic(void *, void *);
BOOL Hud_ShowStatusMessage(void *, u32, u32);
BOOL NetSession_AreAllInState(void *, s32);
u32 NetSession_GetMaxRoundTrip(void *);
u32 NetSession_GetStartMargin(void *);
void Race_ScheduleNetStart(Obj_020316f4 *, s32);
void Hud_StartCountdown(void *);
void CameraManager_SetCamera(Model_020316f4 *, s32, s32);
void Racer_SetEngineSoundOn(Racer_020316f4 *, s32);
s32 CameraManager_GetTrackSection(Model_020316f4 *);
void Track_SetVisibleSection(void *, s32);
s32 Track_FindNearestPathNode(void *, Vec_020316f4 *);
void Track_SelectFogArea(void *, s32);
BOOL DebugMenu_IsOpen(void *);
void DebugMenu_IsPadEnabled(void *, s32);
void OrbitCamera_StartIntro(Anim_020316f4 *);
void Racer_PlayIntroVoice(Racer_020316f4 *);
void Hud_HideContinuePrompt(void *);
void Hud_ShowScreen(void *, s32);
void Racer_UpdateRacePosition(Racer_020316f4 *);
void Race_UpdateTimer(Obj_020316f4 *);
void Race_UpdatePause(Obj_020316f4 *);
void Race_UpdateNetErrors(Obj_020316f4 *);
void SaveData_IncrementU32(void *, void *);
void Race_Update(Obj_020316f4 *o);

}

#pragma thumb on
#pragma opt_propagation off

static inline BOOL IsMode2_020316f4(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline u32 Rand_020316f4_(Rand_020316f4 *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline BOOL Check_020316f4(void) {
    G18_020316f4 *g = gPad;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    if (g->f0 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline Racer_020316f4 *Find_020316f4(void) {
    s32 n;
    s32 i;
    i = 0;
    n = gRace->f774;
    if (n > 0) {
        do {
            if (gRacers[i]->f834 == 0) {
                return gRacers[i];
            }
            i++;
        } while (i < n);
    }
    return gRacers[0];
}

static inline void TimerStart_020316f4(Timer_020316f4 *t, u32 dur, u8 flag) {
    t->dur = dur;
    t->flag = flag;
    t->end = dur + *(vu32 *)0x02fffc3c;
}

/* Mode is fixed to 1 here; the test for 3 survives because opt_propagation is off. */
static inline void SetAnim_020316f4(Obj_020316f4 *o) {
    s32 a = 1;
    Anim_020316f4 *p = o->f48->f4;
    p->b9 = 0;
    p->f10 = 0;
    p->f18 = 0;
    p->f1c = -1;
    if (a == 3) {
        o->f788 /= 2;
    }
    CameraManager_SetCamera(o->f48, 1, 0);
}

void Race_Update(Obj_020316f4 *o)
{
    s32 i;
    u32 u;
    s32 ok;
    s32 a;

    if (o->b78c == 0 && o->b78e == 0) {
        if (o->b7a4 != 0 && o->f50->b10 == 0 && o->f50->b11 == 0) {
            o->b7a4 = 0;
            Hud_SetUiVisible(o->f4c, 1);
        }
        if (gTrackTable->tab[gTrackTable->cur].f18 == 5) {
            if (Rand_020316f4_(&gRandom, 500) == 0 && gScreenFade->f1c == 0 && gScreenFade->b11 == 0) {
                ScreenFade_SetLevel(gScreenFade, 0x7fff, 0xf);
                ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x1000);
                STAudio_Play(0x3977522e, 0, 0);
            }
        }
        CameraManager_Update(o->f48);
        switch (o->f77c) {
        case 0:
            if (NetSession_GetState(NetManager_GetSession(data_027e018c)) == 0xc9) {
                ok = 1;
                u = 0;
                do {
                    if (NetSession_IsPlayerActive(NetManager_GetSession(data_027e018c), u)) {
                        s32 s = NetSession_GetPlayerState(NetManager_GetSession(data_027e018c), u);
                        if (s != 0xc9 && s != 0xca) {
                            ok = 0;
                            break;
                        }
                    }
                } while (++u < 4);
                if (ok) {
                    if (o->f7b0 == 1 && Hud_HideStatusMessage(o->f4c)) {
                        o->f7b0 = 0;
                    }
                    if (o->f7a0 == 0) {
                        if (!IsMode2_020316f4() && data_027e018c != 0 && NetManager_GetWfsShare(data_027e018c)) {
                            WirelessHostLink_RequestSetMpFrequency(NetManager_GetHostLink(data_027e018c), 1);
                        }
                        o->f7a0 = *(vu32 *)0x02fffc3c;
                    }
                    if (NetSession_GetAverageRoundTrip(NetManager_GetSession(data_027e018c)) < 0x10 || *(vu32 *)0x02fffc3c > o->f7a0 + 0xb4) {
                        NetSession_SetState(NetManager_GetSession(data_027e018c), 0xca);
                        if (IsMode2_020316f4() || NetManager_GetWfsShare(data_027e018c)) {
                            LoadingScreen_Stop();
                            STAudio_GetManager()->Stop(0);
                            STAudio_GetManager()->Fade(0x46);
                            BgVram_Init(2, GX_GetSizeOfSubBG());
                            ObjVram_Init(2, GX_GetSizeOfSubOBJ());
                            Hud_Enter(gRace->f4c);
                            Hud_EnableElements(gRace->f4c);
                        } else {
                            AudioManager_PlayMusic(gAudioManager, ((Obj_020316f4 *)gTrack)->f50);
                            STAudio_GetManager()->Fade(0x46);
                        }
                    }
                } else if (!IsMode2_020316f4() && !NetManager_GetWfsShare(data_027e018c) && *(vu32 *)0x02fffc3c > o->f79c + 0x168 && o->f7b0 < 1 && Hud_ShowStatusMessage(o->f4c, 0x1959c577, 0x61fc249e)) {
                    o->f7b0 = 1;
                }
            } else if (NetSession_GetState(NetManager_GetSession(data_027e018c)) == 0xca) {
                if (NetSession_AreAllInState(NetManager_GetSession(data_027e018c), 0xca)) {
                    u32 n = NetSession_GetMaxRoundTrip(NetManager_GetSession(data_027e018c));
                    n += NetSession_GetStartMargin(NetManager_GetSession(data_027e018c));
                    if (n < 10) {
                        n = 10;
                    }
                    if (n > 240) {
                        n = 240;
                    }
                    Race_ScheduleNetStart(o, n + 0xb4);
                }
            } else if (NetSession_GetState(NetManager_GetSession(data_027e018c)) == 0xcb) {
                u32 now = *(vu32 *)0x02fffc3c;
                if (o->f798 <= now + 0xb4) {
                    u32 t = *(vu32 *)0x02fffc3c;
                    o->f780 = 0xb4;
                    o->f798 = 0;
                    o->b784 = 0;
                    Hud_StartCountdown(o->f4c);
                    o->f77c = 1;
                    CameraManager_SetCamera(o->f48, 0, 0);
                    i = 0;
                    if (gRace->f774 > 0) {
                        do {
                        Racer_SetEngineSoundOn(gRacers[i], 1);
                            i++;
                        } while (i < gRace->f774);
                    }
                }
            } else {
                NetSession_SetState(NetManager_GetSession(data_027e018c), 0xca);
            }
            break;
        case 1:
            if (o->b794 != 0 && o->b78c != 0) {
                break;
            }
            if (o->b784 != 0) {
                Vec_020316f4 v;
                void *p = gTrack;
                Track_SetVisibleSection(p, CameraManager_GetTrackSection(o->f48));
                p = gTrack;
                v.x = o->f48->f28;
                v.y = o->f48->f2c;
                v.z = o->f48->f30;
                Track_SelectFogArea(p, Track_FindNearestPathNode(p, &v));
                if (Check_020316f4()) {
                    Racer_020316f4 *r;
                    if (gGameData->bbce == 0) {
                        CameraManager_SetCamera(o->f48, 6, 0);
                        OrbitCamera_StartIntro(o->f48->f18);
                    } else if (o->f780 != 0) {
                        Hud_StartCountdown(o->f4c);
                    }
                    o->f77c = 1;
                    r = Find_020316f4();
                    if (r != 0) {
                        Racer_PlayIntroVoice(r);
                    }
                    o->b784 = 0;
                    Hud_HideContinuePrompt(gRace->f4c);
                    Hud_ShowScreen(gRace->f4c, 0);
                    i = 0;
                    if (gRace->f774 > 0) {
                        do {
                        Racer_SetEngineSoundOn(gRacers[i], 1);
                            i++;
                        } while (i < gRace->f774);
                    }
                    STAudio_GetManager()->SetBgm((u16)((Obj_020316f4 *)gTrack)->f50);
                    STAudio_GetManager()->Fade(0x46);
                }
            } else {
                Model_020316f4 *m = o->f48;
                if (m->f20 == 6) {
                    if (m->f18->b8 == 0) {
                        CameraManager_SetCamera(m, 0, 0x3c);
                        if (o->f780 != 0) {
                            Hud_StartCountdown(o->f4c);
                        }
                    }
                } else if (--o->f780 <= 0) {
                    o->f77c = 2;
                    if (gGameData->bbce == 0) {
                        CameraManager_SetCamera(m, 0, 0);
                    }
                    if (o->timer.dur != 0) {
                        TimerStart_020316f4(&o->timer, o->timer.dur, o->timer.flag);
                    }
                }
            }
            i = 0;
            if (gRace->f774 > 0) {
                do {
                Racer_UpdateRacePosition(gRacers[i]);
                    i++;
                } while (i < gRace->f774);
            }
            break;
        case 2:
            if (gGameData->bbce != 0) {
                if (--o->f788 == 0) {
                    o->f788 = 0x1e;
                    do {
                        switch (Rand_020316f4_(&gRandom, 4)) {
                        case 0:
                            a = 1;
                            break;
                        case 1:
                            a = 0;
                            break;
                        case 2:
                            a = 2;
                            break;
                        case 3:
                            a = 3;
                            break;
                        }
                    } while (a == o->f48->f20);
                    SetAnim_020316f4(o);
                }
            }
            Race_UpdateTimer(o);
            o->f60->Run();
            break;
        case 3:
            if (o->timer.flag == 0) {
                Race_UpdateTimer(o);
            }
            o->f60->Finish();
            break;
        }
    }
    Race_UpdatePause(o);
    Race_UpdateNetErrors(o);
    if (++o->f7a8 % 60 == 0) {
        u8 *p = gGameData->a174;
        SaveData_IncrementU32(p, p + 0x5c);
    }
}

#pragma opt_propagation reset
#pragma thumb reset
