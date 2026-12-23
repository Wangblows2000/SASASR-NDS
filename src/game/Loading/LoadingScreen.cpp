// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Loading/LoadingScreen.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Input/Pad.h"
#include "engine/Movie/Movie.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteRenderer.h"
#include "game/Network/SignalStrengthIcon.h"
#include "libs/NitroSystem/snd/main.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;

struct Anim_02018134 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void SetFrame(u32 f);
};

extern "C" {

extern Anim_02018134 *sLoadingSprites[];

}

static inline u32 GetPlane_A(void)
{
    return (*(vu32 *)DSREG(0x04000000) & 0x1f00) >> 8;
}

static inline void SetPlane_A(u32 p)
{
    *(vu32 *)DSREG(0x04000000) = (*(vu32 *)DSREG(0x04000000) & ~0x1f00) | (p << 8);
}

static inline u32 GetPlane_B(void)
{
    return (*(vu32 *)DSREG(0x04001000) & 0x1f00) >> 8;
}

static inline void SetPlane_B(u32 p)
{
    *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & ~0x1f00) | (p << 8);
}

#pragma thumb on

void LoadingScreen_Draw(void)
{
    if (sLoadingScreen.isActive) {
        u32 n;
        s32 i;
        SetPlane_A(GetPlane_A() | 0x10);
        SetPlane_B(GetPlane_B() | 0x18);
        if (gScreenFade != 0) {
            gScreenFade->useAlphaBlend = 1;
        }
        if ((*(u8 * *)&gRenderList) != 0) {
            (*(u8 * *)&gRenderList)[0x2017] = 0;
        }
        n = (*(u32 *)DSSHARED(0x02fffc3c) - sLoadingScreen.startFrame) / 5;
        for (i = 0; i < 6; i++) {
            u32 f = n % 6;
            if (f >= 4) {
                f = 3;
            }
            sLoadingSprites[i]->SetFrame(f);
            n++;
        }
        SpriteRenderer_Begin();
        Sprite_Draw((Obj_0203d2ec *)sLoadingScreen.textSprite);
        for (i = 0; i < 6; i++) {
            Sprite_Draw((Obj_0203d2ec *)sLoadingSprites[i]);
        }
        if (gSignalStrengthIcon != 0) {
            SignalStrengthIcon_DrawOnLoadingScreen((UnkStruct_0200e290 *)gSignalStrengthIcon);
        }
        SpriteRenderer_End();
    } else {
        SetPlane_B(GetPlane_B() & ~8);
        if (gScreenFade != 0) {
            gScreenFade->useAlphaBlend = 0;
        }
    }
}

void LoadingScreen_CheckLid(void) {
    s32 t0 = *(u8 *)((u8 *)((u8 *)&sLoadingScreen) + 0x1);
    if (t0 != 0) {
        if (*(u8 *)((u8 *)&sLoadingScreen) != 0) {
            s32 t1 = *(u32 *)((u8 *)&gPad);
            if (t1 != 0) {
                ((s32 (*)(...))Pad_UpdateLid)(t1, t0);
            }
        }
    }
}

s32 LoadingScreen_IsActive(void) {
    return *(u8 *)((u8 *)((u8 *)&sLoadingScreen) + 0x1);
}

void LoadingScreen_UpdateSound(void) {
    s32 t0 = *(u32 *)DSSHARED(0x2fffc3c);
    if (t0 != *(u32 *)((u8 *)((u8 *)&sLoadingScreen) + 0x8)) {
        NNS_SndMain();
        *(u32 *)((u8 *)((u8 *)&sLoadingScreen) + 0x8) = t0;
    }
}

#pragma thumb reset

