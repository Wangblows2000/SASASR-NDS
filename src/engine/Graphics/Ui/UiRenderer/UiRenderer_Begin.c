#include <nitro/types.h>
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} UnkStruct_0211aea8;
extern UnkStruct_0211aea8 sUiRenderState;
extern u8 sUiProjection[];
void MTX_OrthoW(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, void *h);
void UiDevice_Begin(void);
void UiRenderer_Begin(void) {
    sUiRenderState.f4 = -0x1000;
    sUiRenderState.f0 = 0x1000;
    sUiRenderState.f8 = 999999;
    MTX_OrthoW(0, 0xc00, 0, 0x1000, 0x1000, 0x64000, 0x1000, sUiProjection);
    UiDevice_Begin();
}
