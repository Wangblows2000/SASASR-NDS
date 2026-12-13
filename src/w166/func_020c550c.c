#include <nitro/types.h>
#include <w43/font.h>

typedef struct UnkDir_020c550c {
    s8 x;
    s8 y;
} UnkDir_020c550c;

typedef struct UnkTextCanvas_020c550c {
    const void *canvas;
    const W43Font *font;
    s32 hSpace;
    s32 vSpace;
} UnkTextCanvas_020c550c;

s32 func_020c4630(const W43Font *f, s32 hSpace, const void *str, const void **pPos);
void func_020c5490(const UnkTextCanvas_020c550c *tc, s32 x, s32 y, u32 color, const void *str, const void **pPos, UnkDir_020c550c dir);

#pragma thumb on
void func_020c550c(const UnkTextCanvas_020c550c *tc, s32 x, s32 y, s32 width, u32 color, u32 flags, const void *str, UnkDir_020c550c dir)
{
    const void *pos;
    s32 lineDx;
    s32 lineDy;
    s32 lineFeed;
    s32 line;

    lineFeed = tc->vSpace + tc->font->res->lineFeed;
    pos = str;
    lineDx = lineFeed * -dir.y;
    lineDy = lineFeed * dir.x;
    line = 0;

    while (pos != NULL) {
        s32 px = x + line * lineDx;
        s32 py = y + line * lineDy;
        s32 off;
        if (flags & 0x800) {
            off = width - func_020c4630(tc->font, tc->hSpace, pos, NULL);
            px += off * dir.x;
            py += off * dir.y;
        } else if (flags & 0x400) {
            off = (width + 1) / 2 - (func_020c4630(tc->font, tc->hSpace, pos, NULL) + 1) / 2;
            px += off * dir.x;
            py += off * dir.y;
        }
        func_020c5490(tc, px, py, color, pos, &pos, dir);
        line++;
    }
}
#pragma thumb reset
