// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02017ec8 { u32 v; };

struct Pos_02017ec8 { s32 x; s32 y; };

struct Sprite_02017ec8 {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void SetFlag(s32 a);
    void SetPos(s32 x, s32 y) { f10 = x; f14 = y; }
    u8 pad4[0xc];
    s32 f10;
    s32 f14;
    u8 pad18[0xc];
    s32 f24;
};

struct State_02017ec8 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    void *f4;
    u32 f8;
    u32 fc;
    Sprite_02017ec8 *f10;
};

struct Info_02017ec8 { u8 language; u8 pad[0x53]; };

extern "C" {
extern State_02017ec8 sLoadingScreen;
extern u8 sLoadingThread[];
extern u8 sMissionEndMarkerTypeHashGuard[];
extern void *gAudioManager;
extern char data_02104698[];
extern char data_021046a8[];
extern const char *kLoadingTextSprites[];
extern Sprite_02017ec8 *sLoadingSprites[];
extern char data_021046c0[];
extern char data_021046d4[];
extern const Pos_02017ec8 kLoadingSpritePositions[];
extern u8 *gRenderList;
extern void *gScreenFade;

void LoadingScreen_ThreadMain(void);
void OS_CreateThread(void *a, void (*cb)(void), s32 c, void *d, s32 e, s32 f);
void OS_WakeupThreadDirect(void *a);
void OS_RescheduleThread(void);
void AudioManager_Mute(void *p);
void SpriteRenderer_ClearOam(void);
u32 NameHash_FromString(Hash_02017ec8 *h, const char *s);
void *BgScreen_Load(const char *s, Hash_02017ec8 h, s32 n);
void BgScreen_LoadVram(void *p, s32 n);
void OS_GetOwnerInfo(Info_02017ec8 *info);
Sprite_02017ec8 *Sprite_Load(const char *s, Hash_02017ec8 h, s32 n);
void Sprite_SetCell(Sprite_02017ec8 *p, s32 n);
Sprite_02017ec8 *AnimatedSprite_Load(const char *s, Hash_02017ec8 h, s32 n);
void OS_WaitVBlankIntr(void);
void ScreenFade_FadeTo(void *p, s32 a, s32 b, s32 c);
void LoadingScreen_Start(void);
}

#pragma thumb on

static inline BOOL IsMode2_02017ec8(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline u32 GetPlane_02017ec8(void) {
    return (*(vu32 *)0x04000000 & 0x1f00) >> 8;
}

static inline void SetPlane_02017ec8(u32 p) {
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (p << 8);
}

static inline u32 GetPlaneSub_02017ec8(void) {
    return (*(vu32 *)0x04001000 & 0x1f00) >> 8;
}

static inline void SetPlaneSub_02017ec8(u32 p) {
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | (p << 8);
}

static inline void SetPos_02017ec8(Sprite_02017ec8 *s, s32 x, s32 y) {
    s->f10 = x;
    s->f14 = y;
}

extern "C" void LoadingScreen_Start(void) {
    Info_02017ec8 info;
    Hash_02017ec8 h1;
    Hash_02017ec8 h2;
    int i;
    const char *name;

    if (sLoadingScreen.f1 != 0) {
        return;
    }
    OS_CreateThread(sLoadingThread, LoadingScreen_ThreadMain, 0, sMissionEndMarkerTypeHashGuard, 0x200, 0x10);
    i = 0;
    OS_WakeupThreadDirect(sLoadingThread);
    OS_RescheduleThread();
    AudioManager_Mute(gAudioManager);
    SetPlane_02017ec8(GetPlane_02017ec8() & ~0x10);
    SetPlaneSub_02017ec8(GetPlaneSub_02017ec8() & ~0x8);
    SpriteRenderer_ClearOam();
    h1.v = NameHash_FromString(&h1, data_02104698);
    sLoadingScreen.f4 = BgScreen_Load(data_021046a8, h1, 2);
    BgScreen_LoadVram(sLoadingScreen.f4, 3);
    OS_GetOwnerInfo(&info);
    name = kLoadingTextSprites[info.language];
    sLoadingScreen.f10 = 0;
    h2.v = NameHash_FromString(&h2, name);
    sLoadingScreen.f10 = Sprite_Load(name, h2, 1);
    Sprite_SetCell(sLoadingScreen.f10, 0);
    sLoadingScreen.f10->SetFlag(0);
    SetPos_02017ec8(sLoadingScreen.f10, 0x80000, 0x60000);
    sLoadingScreen.f10->f24 = 1;
    sLoadingScreen.f10->Update();
    {
        Sprite_02017ec8 **arr = sLoadingSprites;
        for (; i < 6; i++) {
            Hash_02017ec8 h3;
            h3.v = NameHash_FromString(&h3, data_021046c0);
            arr[i] = AnimatedSprite_Load(data_021046d4, h3, 1);
            Sprite_SetCell(arr[i], 0);
            arr[i]->SetFlag(0);
            { s32 y = *(volatile s32 *)&kLoadingSpritePositions[i].y; arr[i]->SetPos(kLoadingSpritePositions[(u32)i].x, y); }
            arr[i]->f24 = 0;
            arr[i]->Update();
        }
    }
    OS_WaitVBlankIntr();
    if (gRenderList != NULL) {
        gRenderList[0x2017] = 0;
    }
    if (gScreenFade != NULL) {
        ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x1000);
    }
    sLoadingScreen.fc = *(vu32 *)0x02fffc3c;
    sLoadingScreen.f0 = IsMode2_02017ec8() ? TRUE : FALSE;
    sLoadingScreen.f1 = 1;
}

#pragma thumb reset
