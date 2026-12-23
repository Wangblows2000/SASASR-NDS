#include <nitro/types.h>

extern const u8 objs_g2d_CharCanvas[4][4][2];
s32 MATH_CountLeadingZerosFunc(u32 x);

#pragma thumb on
u32 GetCharIndex1D(u32 x, u32 y, s32 w, s32 h, s32 sw, s32 sh)
{
    u32 ofs;
    s32 lw;
    s32 lh;
    u32 maskW;
    u32 maskH;
    u32 fw;
    u32 fh;
    ofs = 0;
    for (;;) {
        maskW = ~0u << sw;
        maskH = ~0u << sh;
        fw = w & maskW;
        fh = h & maskH;

        if (fh <= y) {
            ofs += w * fh;
            if (fw <= x) {
                h -= fh;
                ofs += fw * h;
                x -= fw;
                y -= fh;
                w -= fw;
            } else {
                w = fw;
                y -= fh;
                h -= fh;
            }
        } else {
            u32 lowH = ~maskH;
            if (fw <= x) {
                ofs += fw * fh;
                x -= fw;
                w -= fw;
                h = fh;
            } else {
                ofs += (y & maskH) * fw;
                ofs += (x & maskW) << sh;
                ofs += (y & lowH) << sw;
                ofs += x & ~maskW;
                return ofs;
            }
        }
        lw = (w >= 8) ? 3 : 31 - MATH_CountLeadingZerosFunc(w);
        lh = (h >= 8) ? 3 : 31 - MATH_CountLeadingZerosFunc(h);
        sw = objs_g2d_CharCanvas[lh][lw][0];
        sh = objs_g2d_CharCanvas[lh][lw][1];
    }
}
#pragma thumb reset
