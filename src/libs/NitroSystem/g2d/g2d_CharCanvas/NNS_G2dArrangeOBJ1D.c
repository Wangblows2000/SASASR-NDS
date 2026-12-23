#include <nitro/types.h>

#pragma thumb on

typedef struct UnkOam_020c5278 {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} UnkOam_020c5278;

extern const u8 objs_g2d_CharCanvas[4][8];
u32 MATH_CountLeadingZerosFunc(u32 x);
u32 OBJSizeToShape(const u8 *ent);

static inline void Pos_020c5278(UnkOam_020c5278 *oam, int px, int py) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)py | (((u32)px & 0x1ff) << 16);
}

int NNS_G2dArrangeOBJ1D(UnkOam_020c5278 *oam, int w, int h, int x, int y, int mode, int name, int shift) {
    int sw;
    int sh;
    const u8 *ent;
    int bw;
    int bh;
    u32 restW;
    u32 restH;
    int count;
    int j;
    int nx;
    int ny;
    int step;
    int i;
    int py;
    u32 shapeAttr;
    int cs;
    int n;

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
    bw = ent[0];
    bh = ent[1];
    restW = w & (~0u << bw);
    restH = h & (~0u << bh);
    cs = (mode == 0) ? 1 : 2;
    count = 0;
    shapeAttr = OBJSizeToShape(ent);
    nx = w >> bw;
    ny = h >> bh;
    step = ((cs << bw) << bh) >> shift;
    for (i = 0; i < ny; i++) {
        py = y + ((i << bh) << 3);
        for (j = 0; j < nx; j++) {
            u32 a;
            Pos_020c5278(oam, x + ((j << bw) << 3), py);
            a = (oam->attr01 & 0x3fff3fff) | shapeAttr;
            oam->attr2 = (oam->attr2 & ~0x3ff) | name;
            oam->attr01 = (a & 0xffffdfff) | (mode << 13);
            oam++;
            name += step;
        }
    }
    count += nx * ny;
    if (restW < w) {
        u32 rw = w - restW;
        n = NNS_G2dArrangeOBJ1D(oam, rw, restH, x + restW * 8, y, mode, name, shift);
        oam += n;
        count += n;
        name += (cs * rw * restH) >> shift;
    }
    if (restH < h) {
        u32 rh = h - restH;
        n = NNS_G2dArrangeOBJ1D(oam, restW, rh, x, y + restH * 8, mode, name, shift);
        oam += n;
        count += n;
        name += (rh * (cs * restW)) >> shift;
    }
    if (restW < w && restH < h) {
        count += NNS_G2dArrangeOBJ1D(oam, w - restW, h - restH, x + restW * 8, y + restH * 8, mode, name, shift);
    }
    return count;
}

#pragma thumb reset
