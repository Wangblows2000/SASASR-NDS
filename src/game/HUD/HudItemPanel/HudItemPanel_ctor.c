// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// HudItemPanel_ctor main 0x0200b410: diff 59 bytes, 37 insns, 108/104 bytes, cc 2.0/sp2p3, from src/w3/HudItemPanel_ctor.c 2026-12-07T20:14:41
#include <nitro/types.h>

#pragma thumb on

extern u8 HudItemPanel_vtable[];
extern char data_021037d0[];

typedef struct { u32 v; } UnkHash;

typedef struct UnkObj_0200b410 {
    void (**vt)();
    u8 pad4[0xc];
    s32 a;
    s32 b;
    u8 pad18[0xc];
    u32 f24;
} UnkObj_0200b410;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 f7;
    u32 f8;
    s32 a;
    s32 b;
    UnkObj_0200b410 *obj;
    void *items[20];
} UnkStruct_0200b410;

u32 NameHash_FromString(UnkHash *h, const char *s);
UnkObj_0200b410 *Sprite_Load(const char *s, UnkHash h, s32 n);
void Sprite_SetCell(UnkObj_0200b410 *o, s32 n);
void HudItemPanel_LoadIcons(UnkStruct_0200b410 *p);

UnkStruct_0200b410 *HudItemPanel_ctor(UnkStruct_0200b410 *p, s32 a, s32 b) {
    UnkHash h;
    UnkObj_0200b410 *o;
    s32 i;
    const char *name;
    p->vt = HudItemPanel_vtable;
    name = data_021037d0;
    h.v = NameHash_FromString(&h, name);
    o = Sprite_Load(name, h, 1);
    p->obj = o;
    o->a = a;
    o->b = b;
    Sprite_SetCell(p->obj, 0);
    p->obj->vt[6](p->obj, 0);
    p->obj->f24 = 0;
    for (i = 0; i < 20; i++) {
        p->items[i] = NULL;
    }
    p->a = a;
    p->b = b;
    p->f8 = 0;
    p->f7 = 0;
    HudItemPanel_LoadIcons(p);
    return p;
}

#pragma thumb reset
