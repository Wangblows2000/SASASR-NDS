#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
    u8 pad28[3];
    u8 f2b;
} UnkObj_0200a724;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    UnkObj_0200a724 *objs[4];
    s32 f3c;
    s32 f40;
} UnkStruct_0200a724;

typedef struct {
    u8 pad[0x18];
    s32 f18;
    u8 pad1c[0x28 - 0x1c];
} UnkEntry_0200a724;

typedef struct {
    s32 index;
    u8 pad4[8];
    UnkEntry_0200a724 *entries;
} UnkGlobal_0200a724;

extern u8 HudBoostLines_vtable[];
extern UnkGlobal_0200a724 *gTrackTable;
u32 NameHash_FromString(u32 *p, s32 a);
UnkObj_0200a724 *Sprite_Load(s32 a, u32 b, s32 c);
void Sprite_SetCell(UnkObj_0200a724 *o, s32 a);

static inline void SetXY(UnkObj_0200a724 *o, s32 x, s32 y) {
    o->f10 = x;
    o->f14 = y;
}

static inline void Init2(void *sv, s32 i) { UnkStruct_0200a724 *s = (UnkStruct_0200a724 *)sv; SetXY(s->objs[i], 0, 0); s->objs[i]->f24 = 1; s->objs[i]->f2b = 1; }
#pragma thumb on
UnkStruct_0200a724 *HudBoostLines_ctor(UnkStruct_0200a724 *s, s32 a1) {
    s32 i;
    u32 v;
    s32 t;
    s->vt = HudBoostLines_vtable;
    for (i = 0; i < 4; i++) {
        v = NameHash_FromString(&v, a1);
        s->objs[i] = Sprite_Load(a1, v, 1);
        Sprite_SetCell(s->objs[i], 0);
        Init2(s, i);
    }
    s->f7 = 0;
    s->f8 = 0;
    s->f3c = 0;
    s->f40 = 0xc000;
    t = gTrackTable->entries[gTrackTable->index].f18;
    if (t == 4 || t == 6 || t == 10) {
        s->f40 = 0x6000;
    }
    return s;
}
#pragma thumb reset
