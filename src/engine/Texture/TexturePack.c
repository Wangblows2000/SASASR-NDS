#include <nitro/types.h>
#include "engine/Texture/TexturePack.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "libs/NitroSDK/gx/gx_load3d.h"

typedef struct Entry_0203abd8 Entry_0203abd8;
typedef struct W9DictEnt W9DictEnt;

struct W9DictEnt {
    s8 name[0x10];      /* 0x00 */
    u32 size;           /* 0x10 */
    s32 value;          /* 0x14 */
    /* followed by size bytes */
};

struct Entry_0203abd8 {
    u8 name[0x10];
    u32 size;   /* 0x10 */
    u32 info;   /* 0x14 */
};

#pragma thumb on

BOOL TexturePack_NameEquals(const s8 *name, const s8 *str) {
    s8 buf[16];
    s32 i;
    for (i = 0; i < 16; i++) {
        buf[i] = 0;
    }
    for (i = 0; i < 16 && str[i] != 0; i++) {
        buf[i] = str[i];
    }
    for (i = 0; i < 16; i++) {
        if (buf[i] != name[i]) return FALSE;
    }
    return TRUE;
}

s32 TexturePack_FindPalette(TexturePack *dict, const s8 *str) {
    W9DictEnt *e = &(*(W9DictEnt *)&dict->entries);
    u32 i;
    for (i = 0; i < dict->numTextures; i++) {
        e = (W9DictEnt *)((u8 *)(e + 1) + e->size);
    }
    for (i = 0; i < dict->numPalettes; i++) {
        if (TexturePack_NameEquals(e->name, str)) return e->value;
        e = (W9DictEnt *)((u8 *)(e + 1) + e->size);
    }
    return -1;
}

s32 TexturePack_FindTexture(TexturePack *dict, const s8 *str) {
    W9DictEnt *e = &(*(W9DictEnt *)&dict->entries);
    u32 i;
    for (i = 0; i < dict->numTextures; i++) {
        if (TexturePack_NameEquals(e->name, str)) return e->value;
        e = (W9DictEnt *)((u8 *)(e + 1) + e->size);
    }
    return -1;
}

#define NEXT_0203abd8(e) ((Entry_0203abd8 *)((u8 *)((e) + 1) + (e)->size))

static inline void GetSizes_0203abd8(TexturePack *p, u32 *texSize, u32 *plttSize)
{
    Entry_0203abd8 *e;
    u32 i;

    e = &(*(Entry_0203abd8 *)&p->entries);
    *texSize = 0;
    for (i = 0; i < p->numTextures; i++) {
        *texSize += e->size;
        e = NEXT_0203abd8(e);
    }
    *plttSize = 0;
    for (i = 0; i < p->numPalettes; i++) {
        *plttSize += (e->size + 15) & ~15;
        e = NEXT_0203abd8(e);
    }
}

static inline void Load_0203abd8(TexturePack *p)
{
    Entry_0203abd8 *e;
    u32 i;
    u32 addr;

    GX_BeginLoadTex();
    addr = (p->texKey & 0xffff) << 3;
    e = &(*(Entry_0203abd8 *)&p->entries);
    for (i = 0; i < p->numTextures; i++) {
        GX_LoadTex(e + 1, addr, e->size);
        e->info = (e->info & 0xffff0000) | (u16)(addr >> 3);
        addr += e->size;
        e = NEXT_0203abd8(e);
    }
    GX_EndLoadTex();
    GX_BeginLoadTexPltt();
    addr = (p->plttKey & 0xffff) << 3;
    for (i = 0; i < p->numPalettes; i++) {
        GX_LoadTexPltt(e + 1, addr, e->size);
        e->info = addr;
        addr = (addr + e->size + 15) & ~15;
        e = NEXT_0203abd8(e);
    }
    GX_EndLoadTexPltt();
}

void TexturePack_Upload(TexturePack *p, u32 texKey, u32 plttKey)
{
    Entry_0203abd8 *e;
    u32 i;
    u32 texSize;
    u32 plttSize;
    u32 addr;

    GetSizes_0203abd8(p, &texSize, &plttSize);
    if (texKey == 0) {
        p->texKey = (*NNS_GfdDefaultFuncAllocTexVram)(texSize, FALSE, FALSE);
    } else {
        p->texKey = texKey;
    }
    if (plttKey == 0) {
        p->plttKey = (*NNS_GfdDefaultFuncAllocPlttVram)(plttSize, FALSE, FALSE);
    } else {
        p->plttKey = plttKey;
    }
    Load_0203abd8(p);
}

#pragma thumb reset

