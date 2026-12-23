// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkSnd_0200da38 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void Play(u16 id);
    virtual void v25();
    virtual void SetVol(s32 v);
};

struct UnkSpr_0200da38 {
    u8 pad0[0x10];
    fx32 f10;
    fx32 f14;
    u8 pad18[0x30 - 0x18];
    s32 f30;
};

struct UnkHud_0200da38 {
    u8 pad0[4];
    u32 f4;
    s32 f8[5];
    s32 f1c;
    u8 pad20[0x54 - 0x20];
    UnkSpr_0200da38 *f54[8];
    UnkSpr_0200da38 *f74[5][8];
};

struct UnkRacer_0200da38 {
    u8 pad0[0xaa8];
    u32 faa8;
    u8 padaac[0xacc - 0xaac];
    u8 facc;
};

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
    u8 pad40[0x120 - 0x40];
    s32 f120[5];
} UnkSub_0200da38;

struct UnkG64_0200da38 {
    u8 pad0[0xacc];
    UnkSub_0200da38 sub;
};

struct UnkG6c_0200da38 {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x774 - 0x50];
    s32 f774;
    s32 f778;
};

struct UnkStruct_0200da38 {
    u8 pad0[0x10];
    UnkHud_0200da38 *f10;
    u8 pad14[0x9c - 0x14];
    s32 f9c;
    u8 pada0[0xa8 - 0xa0];
    s32 fa8;
    s32 fac;
};

extern "C" {

extern UnkG64_0200da38 *gGameData;
extern UnkG6c_0200da38 *gRace;
extern UnkRacer_0200da38 *gRacers[];
extern void *gAudioManager;
extern void *gRaceResults;
extern u8 gUiSceneManager[];
extern u32 kResultsPlaceTextures[];
extern u8 kResultsGlyphWidths[];
extern void *gRenderList;

void NetStatus_SetIgnoreDisconnects(s32 a);
void NetErrorScreen_SetEnabled(s32 a);
void Hud_HideScreen(void *a, s32 b);
void AudioManager_CancelRevengeMusic(void *a);
UnkSnd_0200da38 *STAudio_GetManager(void);
s32 Race_GetLocalRacer(void *a);
void Racer_PlayResultVoice(s32 a, s32 b);
s32 RaceResults_GetCurrent(void *a);
s32 ResultList_GetNetPlayer(s32 a, s32 b);
void UiSceneManager_HideObject(void *a, u32 b, s32 c);
void UiSceneManager_SwapTexture(void *a, u32 b, u32 c, s32 d);
void UiSceneManager_SetTexture(void *a, u32 b, u32 c);
void UiSceneManager_PlayAnim(void *a, u32 b, u32 c, u32 d, s32 e, s32 f);
void LapTimesPanel_SetTimeDigits(UnkHud_0200da38 *h, s32 v, UnkSpr_0200da38 **row);
void LapTimesPanel_Show(UnkHud_0200da38 *h);
void RenderList_Add(void *a, void *b, s32 c);
void ResultsPanel_Open(UnkStruct_0200da38 *self, u32 mode);

}

#pragma thumb on

static inline void SetPos_0200da38(UnkSpr_0200da38 *e, fx32 x, fx32 y)
{
    e->f10 = x;
    e->f14 = y;
}

static inline BOOL IsDL_0200da38(void)
{
    return *(u16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void ResultsPanel_Open(UnkStruct_0200da38 *self, u32 mode)
{
    BOOL dl;
    s32 rank;
    u32 v;
    s32 n;
    s32 i;
    s32 t;
    u32 j;
    UnkHud_0200da38 *h;

    dl = TRUE;
    self->fa8 = 1;
    self->fac = 0;
    NetStatus_SetIgnoreDisconnects(1);
    if (*(u16 *)0x02fffc40 != 2) {
        dl = FALSE;
    }
    if (dl) {
        NetErrorScreen_SetEnabled(0);
    }
    Hud_HideScreen(gRace->f4c, 0);
    i = 0;
    t = gGameData->sub.f3c;
//V1
    if (t == 0xd || t == 0xe || (u32)t == 0xc) {
//EV1
        rank = mode;
        if (!IsDL_0200da38()) {
            s32 r;
            AudioManager_CancelRevengeMusic(gAudioManager);
            STAudio_GetManager()->Play(mode == 1 ? 0x1c : 0x1d);
            STAudio_GetManager()->SetVol(0x46);
            if ((r = Race_GetLocalRacer(gRace)) != 0) {
                Racer_PlayResultVoice(r, mode == 1 ? 1 : 0);
            }
        }
    } else {
        v = gRacers[ResultList_GetNetPlayer(RaceResults_GetCurrent(gRaceResults), i)]->faa8;
        n = gRace->f774;
        rank = n;
        for (; i < n; i++) {
            if (gRacers[i]->faa8 >= v) {
                rank--;
            } else if (gRacers[i]->facc == 0) {
                rank--;
            }
        }
        rank++;
        if (!IsDL_0200da38()) {
            s32 r;
            AudioManager_CancelRevengeMusic(gAudioManager);
            mode &= ~3;
            STAudio_GetManager()->Play(mode ? 0x1d : 0x1c);
            STAudio_GetManager()->SetVol(0x46);
            if ((r = Race_GetLocalRacer(gRace)) != 0) {
                Racer_PlayResultVoice(r, mode == 0 ? 1 : 0);
            }
        }
    }
    if (rank > 6) {
        rank = 6;
    } else if (rank < 1) {
        rank = 1;
    }
    if (gRace->f778 == 1) {
        UiSceneManager_HideObject(gUiSceneManager, 0x8d273a4a, 1);
    } else {
        UiSceneManager_SwapTexture(gUiSceneManager, 0x8d273a4a, kResultsPlaceTextures[(u32)(rank - 1)], 1);
        UiSceneManager_SetTexture(gUiSceneManager, 0x8d273a4a, kResultsPlaceTextures[(u32)(rank - 1)]);
    }
    UiSceneManager_PlayAnim(gUiSceneManager, 0x91081d04, 0x60b1fef3, 0x797fa9cc, 0, 1);
    self->f9c = 1;
    h = self->f10;
    if (h != 0) {
        h->f1c = 0;
        for (j = 0; j < h->f4; j++) {
            UnkSub_0200da38 *sub = &gGameData->sub;
            s32 v = j >= 5 ? 0 : sub->f120[j];
            fx32 x;
            s32 k;
            h->f8[j] = v;
            h->f1c += v;
            LapTimesPanel_SetTimeDigits(h, h->f8[j], h->f74[j]);
            x = h->f74[j][0]->f10;
            for (k = 0; k < 8; k++) {
                SetPos_0200da38(h->f74[j][k], x, h->f74[j][k]->f14);
                x += kResultsGlyphWidths[h->f74[j][k]->f30] << 12;
            }
        }
        LapTimesPanel_SetTimeDigits(h, h->f1c, h->f54);
        {
            fx32 x = h->f54[0]->f10;
            for (i = 0; i < 8; i++) {
                SetPos_0200da38(h->f54[i], x, h->f54[i]->f14);
                x += kResultsGlyphWidths[h->f54[i]->f30] << 12;
            }
        }
        LapTimesPanel_Show(self->f10);
    }
    RenderList_Add(gRenderList, self, 3);
}

#pragma thumb reset
