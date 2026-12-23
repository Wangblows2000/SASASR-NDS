// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Loading/LoadingScreen.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Movie/Movie.h"
#include "engine/Sprite/BgScreen.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "engine/Sprite/SpriteRenderer.h"
#include "game/Audio/AudioManager.h"
#include "game/Race/GameMode.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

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

struct State_02017ec8_LoadingScreen_Start {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    void *f4;
    u32 f8;
    u32 fc;
    Sprite_02017ec8 *f10;
};

extern "C" {
extern Sprite_02017ec8 *sLoadingSprites[];

}

#pragma thumb on

static inline BOOL IsMode2_02017ec8(void) {
    return *(vu16 *)DSSHARED(0x02fffc40) == 2 ? TRUE : FALSE;
}

static inline u32 GetPlane_02017ec8(void) {
    return (*(vu32 *)DSREG(0x04000000) & 0x1f00) >> 8;
}

static inline void SetPlane_02017ec8(u32 p) {
    *(vu32 *)DSREG(0x04000000) = (*(vu32 *)DSREG(0x04000000) & ~0x1f00) | (p << 8);
}

static inline u32 GetPlaneSub_02017ec8(void) {
    return (*(vu32 *)DSREG(0x04001000) & 0x1f00) >> 8;
}

static inline void SetPlaneSub_02017ec8(u32 p) {
    *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & ~0x1f00) | (p << 8);
}

static inline void SetPos_02017ec8(Sprite_02017ec8 *s, s32 x, s32 y) {
    s->f10 = x;
    s->f14 = y;
}

extern "C" void LoadingScreen_Start(void) {
    OSOwnerInfo info;
    NameHash h1;
    NameHash h2;
    int i;
    const char *name;

    if ((*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f1 != 0) {
        return;
    }
    ((void (*)(void *, void (*)(), s32, void *, s32, s32))OS_CreateThread)(sLoadingThread, LoadingScreen_ThreadMain, 0, ((u8 *)&sMissionEndMarkerTypeHashGuard), 0x200, 0x10);
    i = 0;
    OS_WakeupThreadDirect(sLoadingThread);
    OS_RescheduleThread();
    ((void (*)(void *))AudioManager_Mute)(gAudioManager);
    SetPlane_02017ec8(GetPlane_02017ec8() & ~0x10);
    SetPlaneSub_02017ec8(GetPlaneSub_02017ec8() & ~0x8);
    SpriteRenderer_ClearOam();
    h1.hash = NameHash_FromString(&h1, (const s8 *)data_02104698);
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f4 = BgScreen_Load(data_021046a8, h1, 2);
    BgScreen_LoadVram((UnkStruct_0203d52c *)(*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f4, 3);
    OS_GetOwnerInfo(&info);
    name = kLoadingTextSprites[info.language];
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10 = 0;
    h2.hash = NameHash_FromString(&h2, (const s8 *)name);
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10 = (Sprite_02017ec8 *)Sprite_Load(name, h2, 1);
    Sprite_SetCell((u8 *)(*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10, 0);
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10->SetFlag(0);
    SetPos_02017ec8((*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10, 0x80000, 0x60000);
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10->f24 = 1;
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f10->Update();
    {
        Sprite_02017ec8 **arr = sLoadingSprites;
        for (; i < 6; i++) {
            NameHash h3;
            h3.hash = NameHash_FromString(&h3, (const s8 *)data_021046c0);
            arr[i] = (Sprite_02017ec8 *)AnimatedSprite_Load(data_021046d4, h3, 1);
            Sprite_SetCell((u8 *)arr[i], 0);
            arr[i]->SetFlag(0);
            { s32 y = *(volatile s32 *)&kLoadingSpritePositions[i].to; arr[i]->SetPos(kLoadingSpritePositions[(u32)i].from, y); }
            arr[i]->f24 = 0;
            arr[i]->Update();
        }
    }
    OS_WaitVBlankIntr();
    if ((*(u8 * *)&gRenderList) != NULL) {
        (*(u8 * *)&gRenderList)[0x2017] = 0;
    }
    if ((*(void * *)&gScreenFade) != NULL) {
        ScreenFade_FadeTo((u8 *)(*(void * *)&gScreenFade), 0x7fff, 0, 0x1000);
    }
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).fc = *(vu32 *)DSSHARED(0x02fffc3c);
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f0 = IsMode2_02017ec8() ? TRUE : FALSE;
    (*(State_02017ec8_LoadingScreen_Start *)&sLoadingScreen).f1 = 1;
}

#pragma thumb reset
