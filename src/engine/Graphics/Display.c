#include <nitro/types.h>
#include "engine/Graphics/Display.h"
#include "engine/Graphics/G3dState.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Movie/Movie.h"
#include "engine/Sprite/SpriteRenderer.h"
#include "game/HUD/Hud.h"
#include "game/HUD/HudBoostLines.h"
#include "game/HUD/HudRainbow.h"
#include "game/HUD/MinimapBackground.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Menu/TextureSetupQueue.h"
#include "libs/NitroSDK/gx/gx_g3x.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSystem/g3d/gecom.h"
#include "libs/NitroSystem/g3d/util.h"

#pragma thumb on

u32 Display_AllocTexVram(u32 size) {
    u32 cur;
    u32 end;
    if (size == 0) {
        size = 0x10;
    } else {
        size = (size + 0xf) & ~0xf;
    }
    cur = gDisplayState.texVramUsed;
    end = cur + size;
    if (end > 0x80000) return 0;
    gDisplayState.texVramUsed = end;
    return ((size >> 4) << 16) | ((cur << 13) >> 16);
}

s32 Display_FreeTexVram(void) {
    return 0;
}

u8 *Display_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x2c) = 0;
    *(u32 *)((u8 *)p0 + 0x30) = 0;
    return p0;
}

void Display_OnVBlank(void) {
    gDisplay->vblankCount++;
    if (gScreenFade != 0) ScreenFade_ApplyBlend(gScreenFade);
    if (gHudRainbow != 0) HudRainbow_ApplyBlend((u8 *)gHudRainbow);
    if (gHudBoostLines != 0) HudBoostLines_ApplyBlend((u8 *)gHudBoostLines);
    MinimapBackground_VBlank();
    LoadingScreen_Draw();
    SpriteRenderer_ApplyOam();
    while ((s32)*(vu16 *)DSREG(0x04000006) <= 0xc1) {
        OS_SpinWaitSysCycles(0x188);
    }
    UiVramQueue_Upload();
    if (gTextureSetupQueue != 0) TextureSetupQueue_Update((UnkStruct_0204a04c *)gTextureSetupQueue);
    *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) = *(u32 *)((u8 *)OS_IRQTable + 0x3ff8) | 1;
}

void Display_Init(s32 p0) {
    G3X_Init();
    G3X_InitTable();
    G3X_InitMtxStack();
    NNS_G3dInit();
    G3dState_Init();
    NNS_G3dGeUseFastDma(1);
    Display_Reset((Display *)p0);
}

#pragma thumb reset

