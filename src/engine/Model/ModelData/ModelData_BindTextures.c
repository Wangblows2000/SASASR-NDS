#include <nitro/types.h>
#include <w1/handle.h>

typedef struct {
    char name[0x10];
    u32 f10;
    u32 f14;
    char pname[0x10];
    u32 f28;
    u32 f2c;
} Ent_02038944;

typedef struct {
    UnkStruct_Handle4 h;
    u32 f4;
    u32 f8;
} Slot_02038944;

typedef struct {
    u8 pad0[0x20];
    u8 *f20;
    u8 pad24[0x40 - 0x24];
    Slot_02038944 *f40;
    s32 f44;
} Obj_02038944;

typedef struct {
    u8 *a;
    u8 *b;
    u32 c;
    s32 d;
    u32 e;
} Desc_02038944;

void TextureSlot_ctor(void *);
Slot_02038944 *__cxa_vec_new(u32 n, u32 size, void *ctor, void (*dtor)(void *), u32 x);
u32 TexturePack_FindTexture(u32 h, const char *name);
u32 TexturePack_FindPalette(u32 h, const char *name);
void G3CS_Direct1(Desc_02038944 *d, u32 type, u32 v);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
void Texture_GetDataSizes(u32 fmt, u32 s, u32 t, u32 *w, u32 *h);

#pragma thumb on

void ModelData_BindTextures(Obj_02038944 *o, Ent_02038944 *ents, u32 size, u8 alloc, s32 count, u32 *handles)
{
    Desc_02038944 d;
    u32 h;
    u32 w;
    s32 n;
    s32 i;
    u32 fmt;
    u32 v;
    s32 j;

    n = size / 0x30;
    if (alloc) {
        o->f40 = __cxa_vec_new(n, 0xc, NULL, TextureSlot_ctor, 0);
    } else {
        o->f40 = NULL;
    }
    o->f44 = 0;
    for (i = 0; i < n; ents++, i++) {
        u32 val;
        h = 0;
        fmt = 4;
        if (ents->name[0] != 0) {
            u8 *base;
            v = -1;
            for (j = 0; j < count && v == -1; j++) {
                v = TexturePack_FindTexture(handles[j], ents->name);
            }
            fmt = (v & 0x1c000000) >> 26;
            base = o->f20 + 0x4bc;
            d.a = base + ents->f10;
            d.b = base + ents->f14;
            d.c = 0;
            d.d = -1;
            d.e = 0;
            G3CS_Direct1(&d, 0x2a, (*(u32 *)(base + ents->f14) & 0xc0030000) | v);
            if (alloc) {
                Slot_02038944 *s = o->f40;
                u32 k = o->f44;
                s[k].h.v = NameHash_FromString(&s[k].h, ents->name);
                Texture_GetDataSizes(fmt, (v & 0x700000) >> 20, (v & 0x3800000) >> 23, &w, &h);
                o->f40[o->f44].f4 = ((w >> 4) << 16) | (u16)v;
            }
        }
        if (ents->pname[0] != 0) {
            u32 sh;
            u8 *base;
            v = -1;
            for (j = 0; j < count && v == -1; j++) {
                v = TexturePack_FindPalette(handles[j], ents->pname);
            }
            base = o->f20 + 0x4bc;
            d.a = base + ents->f28;
            d.b = base + ents->f2c;
            d.c = 0;
            d.d = -1;
            d.e = 0;
            sh = 3;
            if (fmt != 2) {
                sh = 4;
            }
            G3CS_Direct1(&d, 0x2b, v >> sh);
            if (!alloc) {
                continue;
            }
            val = ((h >> 3) << 16) | (u16)(v >> 3);
        } else {
            if (!alloc) {
                continue;
            }
            val = 0;
        }
        o->f40[o->f44].f8 = val;
        o->f44++;
    }
}

#pragma thumb reset
