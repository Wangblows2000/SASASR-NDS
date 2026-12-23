// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Anim_02018134 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void SetFrame(u32 f);
};

struct State_021149f8 {
    u8 f0;
    u8 active;
    u8 pad2[0xc - 2];
    u32 startFrame;
    void *f10;
};

struct Screen_02018134 {
    u8 pad0[0x13];
    u8 f13;
};

extern "C" {

extern State_021149f8 sLoadingScreen;
extern Screen_02018134 *gScreenFade;
extern u8 *gRenderList;
extern Anim_02018134 *sLoadingSprites[];
extern void *gSignalStrengthIcon;

void SpriteRenderer_Begin(void);
void Sprite_Draw(void *p);
void SignalStrengthIcon_DrawOnLoadingScreen(void);
void SpriteRenderer_End(void);
void LoadingScreen_Draw(void);

}

static inline u32 GetPlane_A(void)
{
    return (*(vu32 *)0x04000000 & 0x1f00) >> 8;
}

static inline void SetPlane_A(u32 p)
{
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (p << 8);
}

static inline u32 GetPlane_B(void)
{
    return (*(vu32 *)0x04001000 & 0x1f00) >> 8;
}

static inline void SetPlane_B(u32 p)
{
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | (p << 8);
}

#pragma thumb on

void LoadingScreen_Draw(void)
{
    if (sLoadingScreen.active) {
        u32 n;
        s32 i;
        SetPlane_A(GetPlane_A() | 0x10);
        SetPlane_B(GetPlane_B() | 0x18);
        if (gScreenFade != 0) {
            gScreenFade->f13 = 1;
        }
        if (gRenderList != 0) {
            gRenderList[0x2017] = 0;
        }
        n = (*(u32 *)0x02fffc3c - sLoadingScreen.startFrame) / 5;
        for (i = 0; i < 6; i++) {
            u32 f = n % 6;
            if (f >= 4) {
                f = 3;
            }
            sLoadingSprites[i]->SetFrame(f);
            n++;
        }
        SpriteRenderer_Begin();
        Sprite_Draw(sLoadingScreen.f10);
        for (i = 0; i < 6; i++) {
            Sprite_Draw(sLoadingSprites[i]);
        }
        if (gSignalStrengthIcon != 0) {
            SignalStrengthIcon_DrawOnLoadingScreen();
        }
        SpriteRenderer_End();
    } else {
        SetPlane_B(GetPlane_B() & ~8);
        if (gScreenFade != 0) {
            gScreenFade->f13 = 0;
        }
    }
}

#pragma thumb reset
