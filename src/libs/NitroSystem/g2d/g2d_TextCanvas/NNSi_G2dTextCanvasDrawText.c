#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

typedef struct UnkDir_020c55ec {
    s8 x;
    s8 y;
} UnkDir_020c55ec;

typedef struct UnkRect_020c55ec {
    s32 w;
    s32 h;
} UnkRect_020c55ec;

typedef struct UnkTextCanvas_020c55ec {
    const void *canvas;
    const W43Font *font;
    s32 hSpace;
    s32 vSpace;
} UnkTextCanvas_020c55ec;

UnkRect_020c55ec NNSi_G2dFontGetTextRect(const W43Font *f, s32 hSpace, s32 vSpace, const void *str);
void NNSi_G2dTextCanvasDrawTextAlign(const UnkTextCanvas_020c55ec *tc, s32 x, s32 y, s32 areaW, u32 color, u32 flags, const void *str, UnkDir_020c55ec dir);

static inline UnkRect_020c55ec Meas(const UnkTextCanvas_020c55ec *tc, const void *str) {
    UnkRect_020c55ec rect = NNSi_G2dFontGetTextRect(tc->font, tc->hSpace, tc->vSpace, str);
    return rect;
}

void NNSi_G2dTextCanvasDrawText(const UnkTextCanvas_020c55ec *tc, s32 x, s32 y, u32 color, u32 flags, const void *str, UnkDir_020c55ec dir) {
    UnkRect_020c55ec r2;
    s32 off;
    r2 = Meas(tc, str);
    if (flags & 0x10) {
        off = -(r2.w + 1) / 2;
        x += off * dir.x;
        y += off * dir.y;
    } else if (flags & 0x20) {
        off = -r2.w;
        x += off * dir.x;
        y += off * dir.y;
    }
    if (flags & 0x2) {
        off = -(r2.h + 1) / 2;
        x += off * -dir.y;
        y += off * dir.x;
    } else if (flags & 0x4) {
        off = -r2.h;
        x += off * -dir.y;
        y += off * dir.x;
    }
    NNSi_G2dTextCanvasDrawTextAlign(tc, x, y, r2.w, color, flags, str, dir);
}

#pragma thumb reset
