// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct {
    s32 scale;
    s32 f4;
    s32 cur;
} UnkState_020679e0;
extern UnkState_020679e0 sUiRenderState;
extern s32 sUiProjection[16];
extern s32 sUiScaledProjection[16];
void G3_LoadMtx44(const s32 *m);
static inline s32 FxMul_020679e0(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}
void UiRenderer_SetLayer(s32 v) {
    s32 s;
    if (v == sUiRenderState.cur) {
        return;
    }
    sUiRenderState.cur = v;
    s = sUiRenderState.scale;
    sUiScaledProjection[0] = FxMul_020679e0(sUiProjection[0], s);
    sUiScaledProjection[5] = FxMul_020679e0(sUiProjection[5], s);
    sUiScaledProjection[10] = FxMul_020679e0(sUiProjection[10], s);
    sUiScaledProjection[12] = FxMul_020679e0(sUiProjection[12], s);
    sUiScaledProjection[13] = FxMul_020679e0(sUiProjection[13], s);
    sUiScaledProjection[14] = FxMul_020679e0(sUiProjection[14], s);
    sUiScaledProjection[15] = FxMul_020679e0(sUiProjection[15], s);
    *(vu32 *)0x04000440 = 0;
    G3_LoadMtx44(sUiScaledProjection);
    if (sUiRenderState.scale > 0x20) {
        sUiRenderState.scale -= 0x20;
    }
}
