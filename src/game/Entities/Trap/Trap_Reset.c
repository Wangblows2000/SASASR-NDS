#include <nitro/types.h>
#include "w13/rand.h"

typedef struct { s32 x, y, z; } Vec_020352d0;
typedef struct { s32 w[9]; } Blk_020352d0;
typedef struct { u32 v; } Key_020352d0;

typedef struct {
    u8 pad0[4];
    Vec_020352d0 pos;
    Blk_020352d0 b10;
    u8 pad34[0xcc - 0x34];
    Vec_020352d0 tgt;
    Blk_020352d0 bd8;
    u8 padfc[0x108 - 0xfc];
    s32 f108;
    s32 f10c;
    s32 f110;
    u8 pad114[4];
    s32 f118;
    u8 pad11c[0x12c - 0x11c];
    s32 f12c;
    u32 f130;
    s32 f134;
    s32 f138;
    s32 f13c;
} Obj_020352d0;

extern UnkRand_w13 data_0211514c;
extern Key_020352d0 data_021071ac[];

void Trap_ChooseEnemyDirection(Obj_020352d0 *o);
void Trap_UpdatePopup(Obj_020352d0 *o);

#pragma thumb on

void Trap_Reset(Obj_020352d0 *o)
{
    o->pos.x = o->tgt.x;
    o->pos.y = o->tgt.y;
    o->pos.z = o->tgt.z;
    o->b10 = o->bd8;
    if (o->f13c == 0x10 || o->f13c == 0x11) {
        o->f130 = Rand32_w13(&data_0211514c, 0x5dc000);
    } else {
        o->f130 = 0;
    }
    if (o->f138 == 1) {
        Trap_ChooseEnemyDirection(o);
    } else if (o->f138 == 0) {
        o->f134 = 0;
        o->f12c = 200;
        Trap_UpdatePopup(o);
    } else if (o->f138 == 2) {
        if (data_021071ac[11].v == o->f108) {
            o->f108 = -0x1000;
            o->f118 = -0xcd;
        } else {
            o->f108 = 0x1000;
            o->f118 = 0xcd;
        }
        o->f10c = 0x6e;
        o->f110 = 0;
    }
}

#pragma thumb reset
