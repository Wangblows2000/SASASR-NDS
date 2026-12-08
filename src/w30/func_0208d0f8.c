#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 h;
    s8 v;
} UnkDir_0208d0f8;

typedef struct {
    u8 pad0[7];
    u8 enc;
} UnkInfo_0208d0f8;

typedef struct {
    u8 pad0[8];
    UnkInfo_0208d0f8 *info;
} UnkFontRes_0208d0f8;

typedef struct {
    UnkFontRes_0208d0f8 *res;
} UnkFont_0208d0f8;

typedef struct {
    u8 pad0[0x18];
    u8 f18[4];
    UnkFont_0208d0f8 *font;     /* 0x1c */
} UnkObj_0208d0f8;

extern void func_020c55ec(void *p, s32 a1, s32 x, s32 y, s32 a4, s32 a5, UnkDir_0208d0f8 dir);

void func_0208d0f8(UnkObj_0208d0f8 *o, s32 a1, s32 x, s32 y, s32 a4, s32 a5) {
    UnkFont_0208d0f8 *font = o->font;
    UnkDir_0208d0f8 dir;
    UnkDir_0208d0f8 *d;
    dir.h = 0;
    dir.v = 0;
    d = &dir;
    switch (font->res->info->enc) {
    case 0:
    case 7:
        d->h = 1;
        break;
    case 1:
    case 2:
        d->v = 1;
        break;
    case 3:
    case 4:
        d->h = -1;
        break;
    case 5:
    case 6:
        d->v = -1;
        break;
    }
    func_020c55ec(o->f18, a1, x, y, a4, a5, *d);
}

#pragma thumb reset
