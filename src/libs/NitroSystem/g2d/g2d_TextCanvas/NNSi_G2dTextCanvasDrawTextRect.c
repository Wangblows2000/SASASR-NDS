#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

typedef struct UnkDir_020c56a0 {
    s8 x;
    s8 y;
} UnkDir_020c56a0;

typedef struct UnkTextCanvas_020c56a0 {
    const void *canvas;
    const W43Font *font;
    s32 hSpace;
    s32 vSpace;
} UnkTextCanvas_020c56a0;

s32 NNSi_G2dFontGetTextHeight(const W43Font *f, s32 vSpace, const void *str);
void NNSi_G2dTextCanvasDrawTextAlign(const UnkTextCanvas_020c56a0 *tc, s32 x, s32 y, u32 color, u32 p4, u32 flags, const void *str, UnkDir_020c56a0 dir);

void NNSi_G2dTextCanvasDrawTextRect(const UnkTextCanvas_020c56a0 *tc, s32 x, s32 y, u32 color, s32 areaH, u32 p5, u32 flags, const void *str, UnkDir_020c56a0 dir) {
    s32 off;
    s32 h;
    if (flags & 0x100) {
        h = NNSi_G2dFontGetTextHeight(tc->font, tc->vSpace, str);
        off = areaH - h;
        x += off * -dir.y;
        y += off * dir.x;
    } else if (flags & 0x80) {
        h = NNSi_G2dFontGetTextHeight(tc->font, tc->vSpace, str);
        off = (areaH + 1) / 2 - (h + 1) / 2;
        x += off * -dir.y;
        y += off * dir.x;
    }
    NNSi_G2dTextCanvasDrawTextAlign(tc, x, y, color, p5, flags, str, dir);
}

#pragma thumb reset
