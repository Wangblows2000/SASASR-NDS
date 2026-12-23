#include <nitro/types.h>
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "libs/NitroSDK/fx/fx_sincos.h"
#include "libs/NitroSDK/gx/gx_g3imm.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#endif

#pragma optimize_for_size on
static inline s32 FxMul_020679e0(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}
void UiRenderer_SetLayer(s32 v) {
    s32 s;
    if (v == sUiRenderState.currentLayer) {
        return;
    }
    sUiRenderState.currentLayer = v;
    s = sUiRenderState.projectionScale;
#ifdef PLATFORM_DC
    s = dc_ui_layer_scale(v, s);    /* backgrounds go behind the 3D models */
#endif
    sUiScaledProjection[0] = FxMul_020679e0(sUiProjection[0], s);
    sUiScaledProjection[5] = FxMul_020679e0(sUiProjection[5], s);
    sUiScaledProjection[10] = FxMul_020679e0(sUiProjection[10], s);
    sUiScaledProjection[12] = FxMul_020679e0(sUiProjection[12], s);
    sUiScaledProjection[13] = FxMul_020679e0(sUiProjection[13], s);
    sUiScaledProjection[14] = FxMul_020679e0(sUiProjection[14], s);
    sUiScaledProjection[15] = FxMul_020679e0(sUiProjection[15], s);
    DSGE(0x04000440, 0);
    G3_LoadMtx44((s32)sUiScaledProjection);
#ifdef PLATFORM_DC
    sUiRenderState.projectionScale -= dc_ui_layer_step(v, sUiRenderState.projectionScale);
#else
    if (sUiRenderState.projectionScale > 0x20) {
        sUiRenderState.projectionScale -= 0x20;
    }
#endif
}

s32 UiRenderer_MulColorTo5Bit(s32 a, s32 b) {
    s32 x = (a << 12) / 255;
    s32 y = (b << 12) / 255;
    s32 m = (s32)(((s64)x * y + 0x800) >> 12);
    return (((m * 255) >> 12) * 31) / 255;
}

s32 UiRenderer_MulColor(s32 a, s32 b) {
    s32 x = (a << 12) / 255;
    s32 y = (b << 12) / 255;
    s32 m = (s32)(((s64)x * y + 0x800) >> 12);
    return (m * 255) >> 12;
}
#pragma optimize_for_size reset

s32 UiRenderer_HasTexture(s32 package, u32 key) {
    s32 t0 = (s32)UiTextureList_FindTexture((UnkStruct_020675b8 *)gUiTextures, key);
    return (t0 != 0);
}

void UiRenderer_Init(void) {
    UiDevice_Init();
}

void UiRenderer_Shutdown(void) {
    UiDevice_Shutdown();
}

void UiRenderer_Begin(void) {
    sUiRenderState.vertexZ = -0x1000;
#ifdef PLATFORM_DC
    if (!dc_ui_continue())          /* the second screen is drawn in front of the first */
#endif
    sUiRenderState.projectionScale = 0x1000;
    sUiRenderState.currentLayer = 999999;
    MTX_OrthoW(0, 0xc00, 0, 0x1000, 0x1000, 0x64000, 0x1000, (Mtx44_020cd6d4 *)sUiProjection);
    UiDevice_Begin();
}

void UiRenderer_End(void) {
    UiDevice_End();
#ifdef PLATFORM_DC
    dc_ui_end();
#endif
}

#pragma optimize_for_size on
void UiRenderer_BuildMatrix(s32 *m, UnkXform_02067c40 *x, s32 w, s32 h) {
    s32 a;
    MI_CpuCopy8(kIdentityMtx43, m, 0x30);
    a = x->f20;
    if (a != 0) {
        s32 t;
        s32 idx;
        s32 c;
        s32 s;
        if (a & 0x80000000) {
            a += 0x6488;
        }
        idx = (s32)(((s64)((s32)(((s64)a * 0x394bb) >> 12) + 0x800 & ~0xfff) * 0x477d2) >> 24);
        c = (s32)(FX_CosFx64c(idx) >> 20);
        s = (s32)(FX_SinFx64c(idx) >> 20);
        m[0] = c;
        m[4] = c;
        m[1] = s;
        m[3] = -s;
    }
    {
        /* both offsets are read before the first store */
        s32 y = x->f10;
        s32 x0 = x->fc;
        m[9] = ((x0 + w) << 8) + 0x800 & ~0xfff;
        m[10] = (y + h) * 0xc0 + 0x800 & ~0xfff;
    }
}
#pragma optimize_for_size reset

