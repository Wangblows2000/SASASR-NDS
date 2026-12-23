#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} UnkBox_0203eb04;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    UnkBox_0203eb04 f8;
} UnkA_0203eb04;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} UnkB_0203eb04;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkC_0203eb04;

BOOL SpriteRenderer_IsCellVisible(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c) {
    BOOL ret = TRUE;
    s32 dx = b->f10 - c->f0;
    s32 dy = b->f14 - c->f4;
    u16 h = a->f2;
    if ((h >> 11) & 1) {
        UnkBox_0203eb04 *box = &a->f8;
        if (dy + (box->f6 << 12) >= c->fc) {
            return FALSE;
        }
        if (dy + (box->f2 << 12) < 0) {
            ret = FALSE;
        }
        return ret;
    } else {
        s32 r = (u8)((u8)(h & 0x3f) << 2) << 12;
        s32 y0 = dy - r;
        s32 x0 = dx - r;
        s32 x1 = dx + r;
        if (dy > 0 && y0 < c->fc && x1 > 0 && x0 < c->f8) {
            return ret;
        }
        return FALSE;
    }
}

#pragma thumb reset
