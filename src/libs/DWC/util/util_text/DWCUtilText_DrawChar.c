#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 obj[2][8];
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *sWork_util_text;
extern void NNS_G2dCharCanvasDrawChar(void *dst, void *font, s32 x, s32 y, s32 a4, u16 ch);

void DWCUtilText_DrawChar(void *dst, s32 x, s32 y, s32 a3, u16 ch, s32 idx) {
    NNS_G2dCharCanvasDrawChar(dst, sWork_util_text->obj[idx], x, y, a3, ch);
}

#pragma thumb reset
