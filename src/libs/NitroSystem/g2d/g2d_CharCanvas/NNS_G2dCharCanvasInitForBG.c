#include <nitro/types.h>
extern u8 kVTableBG_g2d_CharCanvas[];
void InitCharCanvas(void *p, s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
#pragma thumb on
void NNS_G2dCharCanvasInitForBG(void *p, s32 a, s32 b, s32 c, s32 d) {
    InitCharCanvas(p, a, b, c, d, kVTableBG_g2d_CharCanvas, b);
}
#pragma thumb reset
