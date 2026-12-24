// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Race/Race.h"
#include "engine/Audio/STAudio.h"
#include "engine/Core/DebugMenu.h"
#include "engine/Graphics/Display.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Input/Pad.h"
#include "engine/Movie/Movie.h"
#include "engine/Sprite/BgVram.h"
#include "engine/Sprite/ObjVram.h"
#include "game/Audio/AudioManager.h"
#include "game/Camera/Camera.h"
#include "game/Entities/EntityManager.h"
#include "game/Entities/EntityShadow.h"
#include "game/Entities/Firework.h"
#include "game/HUD/Hud.h"
#include "game/Items/Pickup.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/NetErrorMenu.h"
#include "game/Menu/PauseMenu.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Mission/MissionEndMessages.h"
#include "game/Network/FriendKeyExchange.h"
#include "game/Network/NetErrorScreen.h"
#include "game/Network/NetManager.h"
#include "game/Network/NetSession.h"
#include "game/Network/NetStatus.h"
#include "game/Network/WirelessHostLink.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/Save/GameData.h"
#include "game/Track/Track.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_reset.h"
#ifdef PLATFORM_DC
#include "local_session.h"
extern "C" void hires_drop(void);           /* platform/hires.c */
#endif

typedef struct Ent94_020316f4 Ent94_020316f4;
typedef struct F50_020316f4 F50_020316f4;
typedef struct G64_020316f4 G64_020316f4;
typedef struct G94_020316f4 G94_020316f4;
typedef struct Model_020316f4 Model_020316f4;
typedef struct Obj_020103c4_CameraManager_SetCamera Obj_020103c4_CameraManager_SetCamera;
typedef struct UnkCamSt_02030c44 UnkCamSt_02030c44;
typedef struct UnkStruct_0200ffa4_CameraManager_Update UnkStruct_0200ffa4_CameraManager_Update;
typedef struct UnkStruct_020431e4_NetManager_SendData UnkStruct_020431e4_NetManager_SendData;
typedef struct UnkStruct_0205ee58_AudioManager_Pause UnkStruct_0205ee58_AudioManager_Pause;
typedef struct UnkStruct_0205ef24_AudioManager_Resume UnkStruct_0205ef24_AudioManager_Resume;
typedef struct UnkStruct_027e011c_02031d88 UnkStruct_027e011c_02031d88;

struct UnkStruct_027e011c_02031d88 {
    u8 pad0[0x2c];
    s32 f2c;
    s32 f30;
    s32 f34;
    u8 pad38[0x68 - 0x38];
    u32 f68;
};

struct UnkCamSt_02030c44 {
    u8 pad0[9];
    u8 f9;
    u8 padA[0x10 - 0xa];
    s32 f10;
    u8 pad14[4];
    s32 f18;
    s32 f1c;
};

struct Model_020316f4 {
    u8 pad0[4];
    OrbitCamera *f4;
    u8 pad8[0x18 - 8];
    OrbitCamera *f18;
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

struct G64_020316f4 {
    u8 pad0[0x174];
    u8 a174[0x5c];
    u8 a1d0[0xbce - 0x1d0];
    u8 bbce;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

struct UnkRacer_02030c44 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(BOOL);
    u8 pad4[0x7e8 - 4];
    u8 f7e8;
};

struct UnkCam_02030c44_Race_SetState {
    u8 pad0[4];
    UnkCamSt_02030c44 *f4;
    u8 pad8[0x24 - 8];
    UnkRacer_02030c44 *f24;
};

struct UnkStruct_02030c44_Race_SetState {
    u8 pad0[0x48];
    UnkCam_02030c44_Race_SetState *f48;
    u8 pad4c[0x26c - 0x4c];
    s32 f26c;
    u8 pad270[0x774 - 0x270];
    s32 f774;
    u8 pad778[4];
    s32 f77c;
};

extern "C" {

void Race_SetState(UnkStruct_02030c44_Race_SetState *o, s32 mode)
{
    s32 i;
    UnkCamSt_02030c44 *st;
    if (o->f77c != mode) {
        o->f77c = mode;
        if (mode == 3) {
            if (o->f26c != 0) {
                CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)o->f48, 1, 0);
                st = o->f48->f4;
                st->f9 = 0;
                st->f10 = 0;
                st->f18 = 0;
                st->f1c = -1;
                CameraManager_ResetCurrent((u8 *)o->f48);
            }
            for (i = 0; i < o->f774; i++) {
                if (((UnkRacer_02030c44 * *)gRacers)[i] != o->f48->f24) {
                    ((UnkRacer_02030c44 * *)gRacers)[i]->v14(FALSE);
                    if (NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
                        ((UnkRacer_02030c44 * *)gRacers)[i]->f7e8 = 0;
                    }
                }
            }
        }
    }
}

}

struct UnkObj_02030cd8 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_02030cd8_Race_Shutdown {
    u8 pad0[4];
    UnkObj_02030cd8 *f4;
    u8 pad8[0x48 - 8];
    void *f48;
    UnkObj_02030cd8 *f4c;
    void *f50;
    void *f54;
    UnkObj_02030cd8 *f58;
    void *f5c;
    UnkObj_02030cd8 *f60;
};

extern "C" {

void Race_Shutdown(UnkStruct_02030cd8_Race_Shutdown *o)
{
    void *p;
#ifdef PLATFORM_DC
    LocalSplit_Shutdown();
    hires_drop();
#endif
    if ((*(UnkObj_02030cd8 * *)&sWeatherParticles) != NULL) {
        (*(UnkObj_02030cd8 * *)&sWeatherParticles)->v1();
    }
    (*(UnkObj_02030cd8 * *)&sWeatherParticles) = 0;
    if (o->f4 != NULL) {
        o->f4->v1();
    }
    EntityManager_DestroyAll((EntityManager *)data_027e0060);
    EntityShadow_FreeResources();
    FireworkQuad_FreeResources();
    p = o->f50;
    if (p != NULL) {
        PauseMenu_dtor((s32)p);
        _ZdlPv(p);
    }
    p = o->f54;
    if (p != NULL) {
        NetErrorMenu_dtor((s32)p);
        _ZdlPv(p);
    }
    p = o->f5c;
    if (p != NULL) {
        ((void (*)(void *))MissionEndMessages_dtor)(p);
        _ZdlPv(p);
    }
    if (o->f58 != NULL) {
        o->f58->v1();
    }
    if (o->f4c != NULL) {
        o->f4c->v1();
    }
    if (o->f60 != NULL) {
        o->f60->v1();
    }
    p = o->f48;
    if (p != NULL) {
        CameraManager_dtor((void **)p);
        _ZdlPv(p);
    }
}

}

void Race_AddBoostPad(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x64);
    *(u32 *)((u8 *)p0 + 0x64) = (*(u32 *)((u8 *)p0 + 0x64) + 0x1);
    *(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x68) = p1;
}

void Race_AddPickup(s32 p0, s32 p1) {
    if (*(u8 *)((*(u32 *)((u8 *)*(u32 *)((u8 *)&gTrackTable) + 0xc) + (*(u32 *)*(u32 *)((u8 *)&gTrackTable) * 0x28)) + 0x24) == 0) {
        s32 t0 = *(u32 *)((u8 *)p0 + 0x168);
        *(u32 *)((u8 *)p0 + 0x168) = (*(u32 *)((u8 *)p0 + 0x168) + 0x1);
        *(u32 *)((u8 *)((s32)p0 + (t0 << 2)) + 0x16c) = p1;
    }
}

static inline void copy_02030dc8(VecFx32 *d, const VecFx32 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void Race_AddCameraPoint(Race *o, VecFx32 *v, BOOL flag)
{
    copy_02030dc8(&o->cameraPoints[o->cameraPointCount].position, v);
    o->cameraPoints[o->cameraPointCount].pathNode = Track_FindNearestPathNode(gTrack, (Vec_020339e8 *)v);
    o->cameraPoints[o->cameraPointCount].isTourCamera = flag;
    o->cameraPointCount++;
    if (flag) {
        o->tourPointCount++;
    }
}

struct UnkSnd_02030e4c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(s32);
};

extern "C" {

void Race_SetMessagePause(Race *o, u8 v)
{
    o->paused = v;
    o->messagePause = v;
    (*(u8 * *)&gRenderList)[0x209c] = o->paused;
    data_027e0060[0x64c] = o->paused;
    Hud_SetUiVisible(o->hud, o->paused == 0);
    if (o->paused != 0) {
        Hud_HideScreen(gRace->hud, 0);
        AudioManager_Pause((UnkStruct_0205ee58_AudioManager_Pause *)gAudioManager);
        ((UnkSnd_02030e4c * (*)(void))STAudio_GetManager)()->v26(0x23);
    } else {
        Hud_ShowScreen(gRace->hud, 0);
        AudioManager_Resume((UnkStruct_0205ef24_AudioManager_Resume *)gAudioManager);
        ((UnkSnd_02030e4c * (*)(void))STAudio_GetManager)()->v26(0x46);
    }
}

}

#pragma thumb reset

struct Ui_02030ee4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04();
    virtual void Close();
};

struct Self_02030ee4_Race_UpdatePause {
    u8 pad0[0x4c];
    void *f4c;
    PauseMenu *f50;
    u8 pad54[0x60 - 0x54];
    Ui_02030ee4 *f60;
    u8 pad64[0x77c - 0x64];
    s32 f77c;
    s32 f780;
    u8 pad784[0x78c - 0x784];
    u8 f78c;
    u8 f78d;
    u8 f78e;
    u8 f78f;
    s32 f790;
    u8 f794;
    u8 pad795[0x798 - 0x795];
    u32 f798;
    u8 pad79c[0x7a4 - 0x79c];
    u8 f7a4;
};

static inline BOOL IsMode2_02030ee4(void)
{
    return (BOOL)(*(u16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE);
}

static inline BOOL CheckDone_02030ee4(void)
{
    s32 *p = (*(s32 * *)&gPad);
    if (((s32 (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu)) == 0) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (p[4] == 1) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb on

void Race_UpdatePause(Self_02030ee4_Race_UpdatePause *self)
{
    BOOL ok;
    BOOL ok2;
    s32 n;
    u32 t;
    u8 buf[8];

    if (!self->f78e) {
    if (self->f78f) {
        self->f60->Close();
        return;
    }
    gScreenFade->suppress = (self->f78c && self->f50->isOpen && !self->f50->isClosing) ? 1 : 0;
    if (IsMode2_02030ee4() || LoadingScreen_IsActive()) {
        return;
    }
    if (self->f794) {
        if (self->f78c) {
            if (self->f50->isOpen) {
                ((void (*)(PauseMenu *))PauseMenu_Update)(self->f50);
            }
            self->f78c = self->f50->isOpen;
            if (self->f50->isClosing || !self->f50->isOpen) {
                if (NetManager_GetRemoteLinkType((u8 *)(*(void * *)data_027e018c))) {
                    self->f78c = 1;
                    if (!self->f50->isClosing) {
                        if (((s32 (*)(void *))NetSession_GetState)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) == 0xce) {
                            if (NetSession_AreAllInState((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xce)) {
                                n = ((s32 (*)(void *))NetSession_GetMaxRoundTrip)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) + ((s32 (*)(void *))NetSession_GetStartMargin)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
                                if (n < 10) {
                                    n = 10;
                                }
                                if (n > 0xf0) {
                                    n = 0xf0;
                                }
                                buf[0] = 6;
                                buf[1] = ((u8 (*)(void *))NetSession_GetLocalPlayer)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
                                self->f798 = n + 0xb4 + *(u32 *)DSSHARED(0x02fffc3c);
                                MI_CpuCopy8(&self->f798, &buf[2], 4);
                                NetManager_SendData((UnkStruct_020431e4_NetManager_SendData *)(*(void * *)data_027e018c), (s32)buf, 6, -1);
                                NetSession_ChangeState(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcb);
                            }
                        } else if (((s32 (*)(void *))NetSession_GetState)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c))) == 0xcb) {
                            t = self->f798;
                            if (t != 0 && *(u32 *)DSSHARED(0x02fffc3c) >= t) {
                                self->f78c = 0;
                            } else if (t == *(u32 *)DSSHARED(0x02fffc3c) + 0xb4) {
                                Hud_StartCountdown((Hud *)self->f4c);
                            }
                        } else {
                            ((void (*)(void *, s32))NetSession_SetState)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xce);
                        }
                    }
                }
            }
            (*(u8 * *)&gRenderList)[0x209c] = self->f78c;
            data_027e0060[0x64c] = self->f78c;
            if (!self->f78c) {
                if (self->f77c == 1 && self->f780 != 0) {
                    ((void (*)(void *))Hud_ResumeCountdown)(self->f4c);
                    Hud_SetCountdownVisible((s32)self->f4c, 1);
                }
                Hud_SetUiVisible(self->f4c, 1);
            }
        }
        ok = !self->f78c;
        if (ok) {
            ok = CheckDone_02030ee4();
        }
        if (ok) {
            ok = self->f78d;
            if (ok) {
                ok = TRUE;
                if (gScreenFade->level >= 0x333) {
                    ok = FALSE;
                }
            }
        }
        ok2 = FALSE;
        if (!self->f78c && self->f790 >= 0) {
            ok2 = TRUE;
        }
        if (ok) {
            if (self->f50->isOpen) {
                return;
            }
            if (self->f77c == 1 && self->f780 != 0) {
                ((void (*)(void *))Hud_PauseCountdown)(self->f4c);
                Hud_SetCountdownVisible((s32)self->f4c, 0);
            }
            Hud_SetUiVisible(self->f4c, 0);
            if (NetManager_GetRemoteLinkType((u8 *)(*(void * *)data_027e018c))) {
                ((void (*)(void *, s32))NetSession_SetState)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcd);
            }
            ((void (*)(PauseMenu *, s32, s32))PauseMenu_Open)(self->f50, 0, 0);
            data_027e0060[0x64c] = 1;
            (*(u8 * *)&gRenderList)[0x209c] = 1;
            self->f78c = 1;
            self->f798 = 0;
            self->f790 = -1;
            return;
        }
        if (ok2 && !self->f50->isOpen) {
            ((void (*)(PauseMenu *, s32, s32))PauseMenu_Open)(self->f50, self->f790, 1);
            data_027e0060[0x64c] = 1;
            (*(u8 * *)&gRenderList)[0x209c] = 1;
            self->f78c = 1;
            self->f798 = 0;
            self->f790 = -1;
        }
        return;
    }
    if (self->f50->isOpen) {
        ((void (*)(PauseMenu *))PauseMenu_Update)(self->f50);
        self->f78c = self->f50->exitState != 0;
        return;
    }
    if (self->f50->exitState) {
        gScreenFade->suppress = 0;
        self->f78c = 1;
        return;
    }
    if (CheckDone_02030ee4() && self->f78d && gScreenFade->level < 0x333) {
        Hud_SetUiVisible(self->f4c, 0);
        ((void (*)(PauseMenu *, s32, s32))PauseMenu_Open)(self->f50, 0, 1);
        self->f7a4 = 1;
    }
    }
}

#pragma thumb reset

struct VObj_020312bc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

struct UnkStruct_020312bc_Race_UpdateTimer {
    u8 pad0[0x60];
    VObj_020312bc *f60;
    u8 pad64[0x774 - 0x64];
    s32 f774;
    u8 pad778[0x7c4 - 0x778];
    u32 f7c4;
};

#pragma thumb on

static inline s32 CountActive_020312bc(UnkStruct_020312bc_Race_UpdateTimer *p)
{
    s32 i;
    s32 cnt = 0;
    for (i = 0; i < p->f774; i++) {
        if (gRacers[i]->isFinished == 0)
            cnt++;
    }
    return cnt;
}

extern "C" void Race_UpdateTimer(UnkStruct_020312bc_Race_UpdateTimer *p)
{
    s32 cnt;
    s32 i;
    BOOL fire;
    s32 vol;
    if (NetManager_GetRemoteLinkType((u8 *)(*(void * *)data_027e018c))) {
        Race_UpdateNetTimer((UnkStruct_02031398 *)p);
        return;
    }
    if (CountActive_020312bc(p) == 0)
        return;
    if (p->f7c4 == 0)
        return;
    if (--p->f7c4 == 0)
        p->f60->v8();
    fire = FALSE;
    vol = 0x1000;
    if (p->f7c4 <= 600) {
        if (p->f7c4 > 300) {
            if (p->f7c4 % 60 == 0)
                fire = TRUE;
        } else if (p->f7c4 > 150) {
            if (p->f7c4 % 30 == 0) {
                fire = TRUE;
                vol = 0x119a;
            }
        } else {
            if (p->f7c4 % 15 == 0) {
                fire = TRUE;
                vol = 0x1333;
            }
        }
    }
    if (fire) {
        s32 v = vol;
        ((void (*)(u32, s32 *))STAudio_SetFreqOffset)(0x154b07a0, &v);
        STAudio_PlayNext((const char *)0x154b07a0, 0);
    }
}

static inline void SetPitch_02031398(u32 id, s32 p)
{
    s32 a = p;
    ((void (*)(u32, s32 *))STAudio_SetFreqOffset)(id, &a);
}

void Race_UpdateNetTimer(UnkStruct_02031398 *o)
{
    u32 now;
    BOOL play;
    u32 sec;
    s32 n = 0;
    u32 rem;
    s32 pitch;
    s32 i;

    for (i = 0; i < o->f774; i++) {
        if (gRacers[i]->isFinished == 0) {
            n++;
        }
    }
    if (n == 0 || o->f7c4 == 0) {
        return;
    }
    now = *(vu32 *)DSSHARED(0x02fffc3c);
    if (o->f7cc == 0) {
        o->f7cc = now + o->f7c4;
        sLastTimerBeep = 1000;
    }
    if (o->f7cc <= now) {
        o->f7c4 = 0;
        o->f60->vt[8](o->f60);
    } else {
        o->f7c4 = o->f7cc - now;
    }
    rem = o->f7c4;
    play = FALSE;
    pitch = 0x1000;
    sec = (rem + 14) / 15;
    if (rem <= 600) {
        if (rem > 300) {
            if (sec != sLastTimerBeep && (sec & 3) == 0) {
                play = TRUE;
            }
        } else if (rem > 150) {
            if (sec != sLastTimerBeep && (sec & 1) == 0) {
                play = TRUE;
                pitch = 0x119a;
            }
        } else {
            if (sec != sLastTimerBeep) {
                play = TRUE;
                pitch = 0x1333;
            }
        }
    }
    if (play) {
        SetPitch_02031398(0x154b07a0, pitch);
        STAudio_PlayNext((const char *)0x154b07a0, 0);
        sLastTimerBeep = sec;
    }
}

static inline BOOL Try_020314a8(Race *o, s32 lvl, u32 a, u32 b) {
    if (o->netWarning < lvl && Hud_ShowStatusMessage(o->hud, a, b)) {
        Hud_NotifyMessage(o->hud, 1);
        o->netWarning = lvl;
        o->netWarningFrame = *(vu32 *)DSSHARED(0x02fffc3c);
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsMode2_020314a8(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

void Race_UpdateNetErrors(Race *o) {
    s32 res;
    BOOL handled;
    BOOL played;
    handled = FALSE;
    res = 0;
    played = FALSE;
    if (NetStatus_GetFlags() & 0x18) {
        handled = Try_020314a8(o, 5, 0x1959c577, 0x70c2889a);
        if (handled) {
            if (!(NetStatus_GetFlags() & 8)) {
                NetStatus_SetErrorText(0x82e627b1);
            } else {
                res = NetStatus_IsConnectionLostError();
            }
            played = TRUE;
        }
        handled = TRUE;
    } else if (NetStatus_GetFlags() & 1) {
        if (Try_020314a8(o, 4, 0x1959c577, 0x92bbe319)) {
            NetStatus_SetErrorText(NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3 ? 0xc5769b2e : 0x82e627b1);
            played = TRUE;
        }
        handled = TRUE;
    } else if (NetStatus_GetFlags() & 4) {
        if (Try_020314a8(o, 3, 0x1959c577, 0x944cfd7c)) {
            NetStatus_SetErrorText(NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c)) == 3 ? 0xc5769b2e : 0x82e627b1);
            played = TRUE;
        }
        handled = TRUE;
    } else if (NetStatus_HasRecentDisconnect(300)) {
        s32 i = NetStatus_GetLeftPlayer() * 2;
        Try_020314a8(o, 2, kPlayerDisconnectedTexts[i], kPlayerDisconnectedTexts[(u32)(i + 1)]);
    } else {
        if (o->netWarning == 2 && Hud_HideStatusMessage(o->hud)) {
            Hud_NotifyMessage(o->hud, 0);
            o->netWarning = 0;
            o->netWarningFrame = 0;
        }
    }
    if (handled) {
        if (IsMode2_020314a8()) {
            NetErrorScreen_Show(0);
            return;
        }
        if (o->netErrorMenu != 0) {
            if (o->netErrorMenu->isOpen == 0 || played) {
                o->netErrorMenu->isDisconnectSent = res;
                NetErrorMenu_Open(o->netErrorMenu);
                o->netMenuOpen = 1;
                o->pauseAllowed = 0;
                (*(u8 * *)&gRenderList)[0x209c] = 1;
                data_027e0060[0x64c] = 1;
            }
            NetErrorMenu_Update(o->netErrorMenu);
            if (o->netErrorMenu->isExiting) {
                gScreenFade->suppress = 0;
            } else {
                gScreenFade->suppress = 1;
            }
        } else {
            OS_ResetSystem(0);
        }
    }
}
#pragma thumb reset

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

struct Obj_020316f4_Race_Update {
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
    TrackNameMapEntry timer;
};

#pragma thumb on
#pragma opt_propagation off

static inline BOOL IsMode2_020316f4(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline u32 Rand_020316f4_(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

static inline BOOL Check_020316f4(void) {
    Pad *g = gPad;
    if (!((BOOL (*)(void *))DebugMenu_IsOpen)((*(void * *)&gDebugMenu))) {
        ((void (*)(void *, s32))DebugMenu_IsPadEnabled)((*(void * *)&gDebugMenu), 0);
    } else {
        return FALSE;
    }
    if (g->a == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline Racer *Find_020316f4(void) {
    s32 n;
    s32 i;
    i = 0;
    n = (*(Obj_020316f4_Race_Update * *)&gRace)->f774;
    if (n > 0) {
        do {
            if (gRacers[i]->controllerType == 0) {
                return gRacers[i];
            }
            i++;
        } while (i < n);
    }
    return gRacers[0];
}

static inline void TimerStart_020316f4(TrackNameMapEntry *t, u32 dur, u8 flag) {
    t->nameHash = dur;
    (*(u8 *)&t->theme) = flag;
    t->difficulty = dur + *(vu32 *)DSSHARED(0x02fffc3c);
}

/* Mode is fixed to 1 here; the test for 3 survives because opt_propagation is off. */
static inline void SetAnim_020316f4(Obj_020316f4_Race_Update *o) {
    s32 a = 1;
    OrbitCamera *p = o->f48->f4;
    p->unk_9 = 0;
    p->pitchSpeed = 0;
    p->rotation.a[0] = 0;
    p->rotation.a[1] = -1;
    if (a == 3) {
        o->f788 /= 2;
    }
    CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)o->f48, 1, 0);
}

void Race_Update(Obj_020316f4_Race_Update *o)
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
        if ((*(G94_020316f4 * *)&gTrackTable)->tab[(*(G94_020316f4 * *)&gTrackTable)->cur].f18 == 5) {
            if (Rand_020316f4_(&gRandom, 500) == 0 && gScreenFade->level == 0 && gScreenFade->isFading == 0) {
                ((void (*)(void *, u32, s32))ScreenFade_SetLevel)(gScreenFade, 0x7fff, 0xf);
                ((void (*)(void *, u32, s32, s32))ScreenFade_FadeTo)(gScreenFade, 0x7fff, 0, 0x1000);
                ((void (*)(u32, s32, s32))STAudio_Play)(0x3977522e, 0, 0);
            }
        }
        CameraManager_Update((UnkStruct_0200ffa4_CameraManager_Update *)o->f48);
#ifdef PLATFORM_DC
        LocalSplit_UpdateCamera();
#endif
        switch (o->f77c) {
        case 0:
            if (((s32 (*)(void *))NetSession_GetState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c))) == 0xc9) {
                ok = 1;
                u = 0;
                do {
                    if (((BOOL (*)(void *, s32))NetSession_IsPlayerActive)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)), u)) {
                        s32 s = ((s32 (*)(void *, s32))NetSession_GetPlayerState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)), u);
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
                        if (!IsMode2_020316f4() && (*(void * *)data_027e018c) != 0 && ((BOOL (*)(void *))NetManager_GetWfsShare)((*(void * *)data_027e018c))) {
                            ((void (*)(void *, s32))WirelessHostLink_RequestSetMpFrequency)(((void * (*)(void *))NetManager_GetHostLink)((*(void * *)data_027e018c)), 1);
                        }
                        o->f7a0 = *(vu32 *)DSSHARED(0x02fffc3c);
                    }
                    if (((s32 (*)(void *))NetSession_GetAverageRoundTrip)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c))) < 0x10 || *(vu32 *)DSSHARED(0x02fffc3c) > o->f7a0 + 0xb4) {
                        ((void (*)(void *, s32))NetSession_SetState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)), 0xca);
                        if (IsMode2_020316f4() || ((BOOL (*)(void *))NetManager_GetWfsShare)((*(void * *)data_027e018c))) {
                            LoadingScreen_Stop();
                            ((Snd_020316f4 * (*)(void))STAudio_GetManager)()->Stop(0);
                            ((Snd_020316f4 * (*)(void))STAudio_GetManager)()->Fade(0x46);
                            BgVram_Init(2, ((s32 (*)(void))GX_GetSizeOfSubBG)());
                            ObjVram_Init(2, ((s32 (*)(void))GX_GetSizeOfSubOBJ)());
                            Hud_Enter((Hud *)(*(Obj_020316f4_Race_Update * *)&gRace)->f4c);
                            Hud_EnableElements((Hud *)(*(Obj_020316f4_Race_Update * *)&gRace)->f4c);
                        } else {
                            AudioManager_PlayMusic((*(void * *)&gAudioManager), (u32)((Obj_020316f4_Race_Update *)(*(void * *)&gTrack))->f50);
                            ((Snd_020316f4 * (*)(void))STAudio_GetManager)()->Fade(0x46);
                        }
                    }
                } else if (!IsMode2_020316f4() && !((BOOL (*)(void *))NetManager_GetWfsShare)((*(void * *)data_027e018c)) && *(vu32 *)DSSHARED(0x02fffc3c) > o->f79c + 0x168 && o->f7b0 < 1 && Hud_ShowStatusMessage(o->f4c, 0x1959c577, 0x61fc249e)) {
                    o->f7b0 = 1;
                }
            } else if (((s32 (*)(void *))NetSession_GetState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c))) == 0xca) {
                if (((BOOL (*)(void *, s32))NetSession_AreAllInState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)), 0xca)) {
                    u32 n = ((u32 (*)(void *))NetSession_GetMaxRoundTrip)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)));
                    n += ((u32 (*)(void *))NetSession_GetStartMargin)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)));
                    if (n < 10) {
                        n = 10;
                    }
                    if (n > 240) {
                        n = 240;
                    }
                    ((void (*)(Obj_020316f4_Race_Update *, s32))Race_ScheduleNetStart)(o, n + 0xb4);
                }
            } else if (((s32 (*)(void *))NetSession_GetState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c))) == 0xcb) {
                u32 now = *(vu32 *)DSSHARED(0x02fffc3c);
                if (o->f798 <= now + 0xb4) {
                    u32 t = *(vu32 *)DSSHARED(0x02fffc3c);
                    o->f780 = 0xb4;
                    o->f798 = 0;
                    o->b784 = 0;
                    ((void (*)(void *))Hud_StartCountdown)(o->f4c);
                    o->f77c = 1;
                    CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)o->f48, 0, 0);
                    i = 0;
                    if ((*(Obj_020316f4_Race_Update * *)&gRace)->f774 > 0) {
                        do {
                        ((void (*)(Racer *, s32))Racer_SetEngineSoundOn)(gRacers[i], 1);
                            i++;
                        } while (i < (*(Obj_020316f4_Race_Update * *)&gRace)->f774);
                    }
                }
            } else {
                ((void (*)(void *, s32))NetSession_SetState)(((void * (*)(void *))NetManager_GetSession)((*(void * *)data_027e018c)), 0xca);
            }
            break;
        case 1:
            if (o->b794 != 0 && o->b78c != 0) {
                break;
            }
            if (o->b784 != 0) {
                VecFx32 v;
                void *p = (*(void * *)&gTrack);
                ((void (*)(void *, s32))Track_SetVisibleSection)(p, ((s32 (*)(Model_020316f4 *))CameraManager_GetTrackSection)(o->f48));
                p = (*(void * *)&gTrack);
                v.x = o->f48->f28;
                v.y = o->f48->f2c;
                v.z = o->f48->f30;
                ((void (*)(void *, s32))Track_SelectFogArea)(p, ((s32 (*)(void *, VecFx32 *))Track_FindNearestPathNode)(p, &v));
                if (Check_020316f4()) {
                    Racer *r;
                    if ((*(G64_020316f4 * *)&gGameData)->bbce == 0) {
                        CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)o->f48, 6, 0);
                        OrbitCamera_StartIntro(o->f48->f18);
                    } else if (o->f780 != 0) {
                        ((void (*)(void *))Hud_StartCountdown)(o->f4c);
                    }
                    o->f77c = 1;
                    r = Find_020316f4();
                    if (r != 0) {
                        Racer_PlayIntroVoice(r);
                    }
                    o->b784 = 0;
                    ((void (*)(void *))Hud_HideContinuePrompt)((*(Obj_020316f4_Race_Update * *)&gRace)->f4c);
                    ((void (*)(void *, s32))Hud_ShowScreen)((*(Obj_020316f4_Race_Update * *)&gRace)->f4c, 0);
                    i = 0;
                    if ((*(Obj_020316f4_Race_Update * *)&gRace)->f774 > 0) {
                        do {
                        ((void (*)(Racer *, s32))Racer_SetEngineSoundOn)(gRacers[i], 1);
                            i++;
                        } while (i < (*(Obj_020316f4_Race_Update * *)&gRace)->f774);
                    }
                    ((Snd_020316f4 * (*)(void))STAudio_GetManager)()->SetBgm((u16)((Obj_020316f4_Race_Update *)(*(void * *)&gTrack))->f50);
                    ((Snd_020316f4 * (*)(void))STAudio_GetManager)()->Fade(0x46);
                }
            } else {
                Model_020316f4 *m = o->f48;
                if (m->f20 == 6) {
                    if (m->f18->isSweeping == 0) {
                        CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)m, 0, 0x3c);
                        if (o->f780 != 0) {
                            ((void (*)(void *))Hud_StartCountdown)(o->f4c);
                        }
                    }
                } else if (--o->f780 <= 0) {
                    o->f77c = 2;
                    if ((*(G64_020316f4 * *)&gGameData)->bbce == 0) {
                        CameraManager_SetCamera((Obj_020103c4_CameraManager_SetCamera *)m, 0, 0);
                    }
                    if (o->timer.nameHash != 0) {
                        TimerStart_020316f4(&o->timer, o->timer.nameHash, (*(u8 *)&o->timer.theme));
                    }
                }
            }
            i = 0;
            if ((*(Obj_020316f4_Race_Update * *)&gRace)->f774 > 0) {
                do {
                Racer_UpdateRacePosition(gRacers[i]);
                    i++;
                } while (i < (*(Obj_020316f4_Race_Update * *)&gRace)->f774);
            }
            break;
        case 2:
            if ((*(G64_020316f4 * *)&gGameData)->bbce != 0) {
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
            ((void (*)(Obj_020316f4_Race_Update *))Race_UpdateTimer)(o);
            o->f60->Run();
            break;
        case 3:
            if ((*(u8 *)&o->timer.theme) == 0) {
                ((void (*)(Obj_020316f4_Race_Update *))Race_UpdateTimer)(o);
            }
            o->f60->Finish();
            break;
        }
    }
    ((void (*)(Obj_020316f4_Race_Update *))Race_UpdatePause)(o);
    ((void (*)(Obj_020316f4_Race_Update *))Race_UpdateNetErrors)(o);
    if (++o->f7a8 % 60 == 0) {
        u8 *p = (*(G64_020316f4 * *)&gGameData)->a174;
        ((void (*)(void *, void *))SaveData_IncrementU32)(p, p + 0x5c);
    }
}

#pragma opt_propagation reset

BOOL Race_BeginSkydomeDraw(void)
{
    TrackNameMapEntry *v = (TrackNameMapEntry *)((*(u8 * *)&gRenderList) + 0x2038);
    u16 idx;
    s32 x, y, z;
    x = v->nameHash;
    y = v->theme;
    z = v->difficulty;
    (*(UnkStruct_027e011c_02031d88 *)&data_027e011c).f2c = x >> 3;
    (*(UnkStruct_027e011c_02031d88 *)&data_027e011c).f30 = y >> 3;
    (*(UnkStruct_027e011c_02031d88 *)&data_027e011c).f34 = z >> 3;
    idx = (u16)(((s64)gDisplay->fovy * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
#ifdef PLATFORM_DC
    s32 sine = FX_SinCosTable_[(idx >> 4) * 2], cosine = FX_SinCosTable_[(idx >> 4) * 2 + 1], aspect = 0x1555;
    LocalSplit_Projection(&sine, &cosine, &aspect);
    MTX_PerspectiveW(sine, cosine, aspect, 1, 0x1964000, 0x800, (Mtx44_020cd588 *)((u8 *)&data_027e00a4));
#else
    MTX_PerspectiveW(FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], 0x1555, 1, 0x1964000, 0x800, (Mtx44_020cd588 *)((u8 *)&data_027e00a4));
#endif
    (*(UnkStruct_027e011c_02031d88 *)&data_027e011c).f68 |= 1;
    return TRUE;
}

s32 Race_EndSkydomeDraw(void) {
    Display_UpdateProjection((Display *)*(u32 *)((u8 *)&gDisplay));
    return 1;
}

Racer *Race_FindRacerByNetPlayer(Race *o, s32 id)
{
    s32 i;
    for (i = 0; i < o->racerCount; i++) {
        if (id == gRacers[i]->netPlayer) {
            return gRacers[i];
        }
    }
    return (Racer *)NULL;
}

Racer *Race_GetLocalRacer(Race *o)
{
    s32 i;
    for (i = 0; i < o->racerCount; i++) {
        if (gRacers[i]->controllerType == 0) {
            return gRacers[i];
        }
    }
    return gRacers[0];
}

void Race_ScheduleNetStart(Race *o, s32 t)
{
    u8 buf[8];
    if (t <= 0) {
        t = NetSession_GetMaxRoundTrip((u8 *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        t += ((s32 (*)(void *))NetSession_GetStartMargin)((void *)NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
        if (t < 10) {
            t = 10;
        }
        if (t > 240) {
            t = 240;
        }
        t += 180;
    }
    buf[0] = 5;
    buf[1] = NetSession_GetLocalPlayer(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)));
    o->netStartFrame = t + *(s32 *)DSSHARED(0x02fffc3c);
    NetSession_SetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), o->netStartFrame);
    MI_CpuCopy8(&o->netStartFrame, &buf[2], 4);
    NetManager_SendData((UnkStruct_020431e4_NetManager_SendData *)(*(void * *)data_027e018c), (s32)buf, 6, -1);
    NetSession_ChangeState(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcb);
}

s32 Race_CountStillRacing(Race *o)
{
    s32 n = 0;
    s32 i;
    Racer *r;
    for (i = 0; i < o->racerCount; i++) {
        r = gRacers[i];
        Racer_UpdateRacePosition(r);
        if (r->isFinished == 0 && !Racer_IsDisconnected((s32)r)) {
            n++;
        }
    }
    return n;
}

void Race_SetTimer(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x7c4) = p1;
    *(u8 *)((u8 *)p0 + 0x7c8) = p2;
    *(u32 *)((u8 *)p0 + 0x7cc) = ((s32)p1 + *(u32 *)DSSHARED(0x2fffc3c));
}

s32 Race_GetTimer(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x7c4);
}

void Race_SendRacerResult(Race *o, Racer *r)
{
    RacerFinishState c;
    u8 buf[0x50];
    if (r->isResultSent == 0 && r->controllerType == 0 && NetManager_GetLinkType((u8 *)(*(void * *)data_027e018c))) {
        Racer_WriteFinishState(r, &c);
        buf[0] = 8;
        buf[1] = r->netPlayer;
        MI_CpuCopy8(&c, &buf[2], sizeof(c));
        NetManager_SendData((UnkStruct_020431e4_NetManager_SendData *)(*(void * *)data_027e018c), (s32)buf, 0x4e, -1);
        NetSession_DelaySend(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 10);
        r->isResultSent = 1;
        o->resultMask |= 1 << r->netPlayer;
    }
}

s32 Race_HasAllRacerResults(s32 p0) {
    s32 t1 = NetManager_GetSession((u8 *)(*(u32 *)data_027e018c));
    s32 t0 = ((s32 (*)(s32))NetSession_GetPlayerMask)(t1);
    if ((t0 & ~*(u32 *)((u8 *)p0 + 0x7ac)) == 0) {
        return 1;
    }
    return 0;
}

void Race_OnNetStateChanged(void *unused, UnkMsg_02032050 *m)
{
    switch (m->type) {
    case 0xca:
    case 0xcb:
    case 0xcc:
        break;
    case 0xcd:
        gRace->pausedByPlayer = m->val;
        break;
    case 0xce:
    case 0xcf:
        break;
    }
}

void Race_OnNetMessage(void *unused, FriendKeyMessage *m)
{
    u8 buf[0x4c];
    u32 t5;
    u32 t6;
    switch (m->type) {
    case 5: {
        Race *g = gRace;
        u8 id = m->sender;
        MI_CpuCopy8(((u8 *)&m->destinationMask), &t5, 4);
        t5 = NetSession_ToLocalTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), t5, id);
        if (t5 < *(vu32 *)DSSHARED(0x02fffc3c))
            break;
        if (g->netStartFrame == 0 || t5 < g->netStartFrame) {
            g->netStartFrame = t5;
            NetSession_SetStartTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), t5);
        }
        NetSession_ChangeState(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcb);
        return;
    }
    case 6: {
        Race *g = gRace;
        u8 id = m->sender;
        MI_CpuCopy8(((u8 *)&m->destinationMask), &t6, 4);
        t6 = NetSession_ToLocalTime(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), t6, id);
        if (t6 < *(vu32 *)DSSHARED(0x02fffc3c))
            break;
        if (g->netStartFrame == 0 || t6 < g->netStartFrame)
            g->netStartFrame = t6;
        NetSession_ChangeState(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)), 0xcb);
        return;
    }
    case 8: {
        Race *g = gRace;
        u8 id = m->sender;
        Racer *r;
        s32 i;
        for (i = 0; i < g->racerCount; i++) {
            r = gRacers[i];
            if (id == r->netPlayer)
                goto found;
        }
        r = 0;
    found:
        g->resultMask |= 1 << id;
        if (r == 0)
            break;
        MI_CpuCopy8(((u8 *)&m->destinationMask), buf, 0x4c);
        Racer_ReadFinishState((UnkStruct_0202ce48 *)r, (RacerFinishState *)buf);
        if (g->state == 3)
            Racer_UpdateRacePosition(r);
        return;
    }
    case 4:
        FriendKeyExchange_OnMessage((UnkStruct_020414d4 *)(NetManager_GetSession((u8 *)(*(void * *)data_027e018c)) + 0x440), m);
        break;
    }
}
#pragma thumb reset

