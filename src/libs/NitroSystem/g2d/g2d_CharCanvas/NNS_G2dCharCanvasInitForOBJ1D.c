#include <nitro/types.h>

#pragma thumb on

typedef struct UnkShape_020c50e4 {
    u32 shape : 8;
    u32 size : 8;
    u32 pad : 16;
} UnkShape_020c50e4;

extern const u8 objs_g2d_CharCanvas[4][8];
extern u8 kVTableOBJ1D_g2d_CharCanvas[];
u32 MATH_CountLeadingZerosFunc(u32 x);
void InitCharCanvas(void *dst, u32 p1, s32 w, s32 h, u32 p4, void *p5, UnkShape_020c50e4 shape);

void NNS_G2dCharCanvasInitForOBJ1D(void *dst, u32 p1, s32 w, s32 h, u32 p4) {
    UnkShape_020c50e4 s;
    s32 sw;
    s32 sh;
    const u8 *ent;
    if (w >= 8) {
        sw = 3;
    } else {
        sw = 31 - MATH_CountLeadingZerosFunc(w);
    }
    if (h >= 8) {
        sh = 3;
    } else {
        sh = 31 - MATH_CountLeadingZerosFunc(h);
    }
    ent = &objs_g2d_CharCanvas[sh][sw * 2];
    s.shape = ent[0];
    s.size = ent[1];
    InitCharCanvas(dst, p1, w, h, p4, kVTableOBJ1D_g2d_CharCanvas, s);
}

#pragma thumb reset
