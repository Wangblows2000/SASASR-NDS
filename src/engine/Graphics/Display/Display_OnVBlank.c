#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02038bb8 {
    u8 unk0[0x18];
    s32 frame;
} UnkStruct_02038bb8;

extern UnkStruct_02038bb8 *gDisplay;
extern u8 OS_IRQTable[];
extern void *gScreenFade;
extern void *gHudRainbow;
extern void *gHudBoostLines;
extern void *gTextureSetupQueue;

extern void ScreenFade_ApplyBlend(void *p);
extern void HudRainbow_ApplyBlend(void *p);
extern void HudBoostLines_ApplyBlend(void *p);
extern void MinimapBackground_VBlank(void);
extern void LoadingScreen_Draw(void);
extern void SpriteRenderer_ApplyOam(void);
extern void OS_SpinWaitSysCycles(u32 n);
extern void UiVramQueue_Upload(void);
extern void TextureSetupQueue_Update(void *p);

void Display_OnVBlank(void) {
    gDisplay->frame++;
    if (gScreenFade != 0) ScreenFade_ApplyBlend(gScreenFade);
    if (gHudRainbow != 0) HudRainbow_ApplyBlend(gHudRainbow);
    if (gHudBoostLines != 0) HudBoostLines_ApplyBlend(gHudBoostLines);
    MinimapBackground_VBlank();
    LoadingScreen_Draw();
    SpriteRenderer_ApplyOam();
    while ((s32)*(vu16 *)0x04000006 <= 0xc1) {
        OS_SpinWaitSysCycles(0x188);
    }
    UiVramQueue_Upload();
    if (gTextureSetupQueue != 0) TextureSetupQueue_Update(gTextureSetupQueue);
    *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) = *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) | 1;
}

#pragma thumb reset
