#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
} UnkModel_0200a1d0;

typedef struct {
    u8 pad0[7];
    u8 f7;
    u32 f8;
    s32 fc;
    s32 f10;
    u8 pad14[4];
    UnkModel_0200a1d0 *parts[10];
    u32 f40;
    s32 f44;
    s32 f48;
} UnkObj_0200a1d0;

typedef struct {
    u8 pad[0xbc4];
    u32 fbc4;
} UnkG_0200a1d0;

extern UnkG_0200a1d0 *gGameData;
extern s16 FX_SinCosTable_[];

void Sprite_SetCell(UnkModel_0200a1d0 *m, s32 mode);

#pragma thumb on

void HudAimStars_Update(UnkObj_0200a1d0 *o, u8 *p)
{
    s32 i;
    s32 x;
    UnkModel_0200a1d0 *m;
    s32 j;
    s32 s;

    if (!o->f7) {
        return;
    }
    if (o->f8 == (u32)-1) {
        u32 n = gGameData->fbc4;
        for (i = 0; i < 10; i++) {
            if ((u32)i < n) {
                Sprite_SetCell(o->parts[i], 2);
            } else {
                Sprite_SetCell(o->parts[i], 0);
            }
        }
        o->f8 = 0;
    }
    if (o->f48 == 0) {
        u32 n = gGameData->fbc4;
        u32 tgt = *(u32 *)(p + 0x7e0);
        u32 cur = o->f8;
        if (cur != tgt) {
            o->f44 = 0;
            if (tgt > cur) {
                o->f40 = cur;
                o->f48 = 1;
                Sprite_SetCell(o->parts[cur], 1);
                o->f8++;
            } else {
                cur--;
                o->f8 = cur;
                o->f40 = cur;
                if (cur < n) {
                    Sprite_SetCell(o->parts[cur], 2);
                } else {
                    Sprite_SetCell(o->parts[cur], 0);
                }
                o->f48 = 1;
            }
        }
    }
    if (o->f48 != 0) {
        if (o->f48 == 2) {
            o->f44 += 0x800;
        } else {
            o->f44 += 0x1000;
        }
        s = FX_SinCosTable_[(*(volatile s32 *)&o->f44 >> 4) * 2] + 0x1000;
        m = o->parts[o->f40];
        m->f18 = s;
        m->f1c = s;
        if (o->f44 >= 0x8000) {
            o->f48 = 0;
        }
    }
    {
    s32 xx;
    xx = o->fc;
    for (j = 0; j < 10; j++) {
        s32 y = o->f10;
        m = o->parts[j];
        m->f10 = xx;
        m->f14 = y;
        xx += 0xe000;
    }
    }
}

#pragma thumb reset
