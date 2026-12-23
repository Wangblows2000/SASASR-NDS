// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200bd40 {
    u32 v;
};

struct Model_0200bd40 {
    u8 pad0[0x24];
    s32 f24;
};

struct Entry_0200bd40 {
    s32 f0;
    u8 pad4[0x1c];
    Model_0200bd40 *model;
};

struct UnkStruct_0200bd40 {
    void *vt;
    u8 pad4[3];
    u8 f7;
    Entry_0200bd40 entries[16];
    Entry_0200bd40 *ptrs[16];
    s32 f288[6];
};

extern "C" {
extern void *HudWinStars_vtable[];
u32 NameHash_FromString(Hash_0200bd40 *h, const char *s);
Model_0200bd40 *Sprite_Load(const char *name, Hash_0200bd40 h, s32 n);
void Sprite_SetCell(Model_0200bd40 *m, s32 mode);
UnkStruct_0200bd40 *HudWinStars_ctor(UnkStruct_0200bd40 *o, const char *name);
}

#pragma thumb on

UnkStruct_0200bd40 *HudWinStars_ctor(UnkStruct_0200bd40 *o, const char *name)
{
    s32 i;
    u8 *base;

    o->vt = HudWinStars_vtable;
    base = (u8 *)o;
    base += 8;
    for (i = 0; i < 16; i++) {
        Hash_0200bd40 h;
        h.v = NameHash_FromString(&h, name);
        /* object base biased by the entry offset, so entries[0] is entry i */
        UnkStruct_0200bd40 *q = (UnkStruct_0200bd40 *)((u8 *)o + i * 0x24);
        q->entries[0].model = Sprite_Load(name, h, 1);
        Sprite_SetCell(q->entries[0].model, 0);
        o->entries[i].model->f24 = 0;
        o->entries[i].f0 = 0;
        o->ptrs[i] = (Entry_0200bd40 *)(base + i * 0x24);
    }
    o->f7 = 0;
    o->f288[0] = 0;
    o->f288[1] = 0;
    o->f288[2] = 0;
    o->f288[3] = 0;
    o->f288[4] = 0;
    o->f288[5] = 0;
    return o;
}

#pragma thumb reset
