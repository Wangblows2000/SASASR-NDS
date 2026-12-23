#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 key0;
    u16 size0;
    u16 padE;
    u16 flags0;
    u16 pad12;
    u32 ofs0;
    u32 key1;
    u16 size1;
    u16 pad1E;
    u16 flags1;
    u16 pad22;
    u32 ofs1;
    u32 ofsIdx;
} UnkTex_020c59b8;

void GX_BeginLoadTex(void);
void GX_LoadTex(void *src, u32 dst, u32 size);
void GX_EndLoadTex(void);

void NNS_G3dTexLoad(UnkTex_020c59b8 *t, BOOL begin) {
    u32 sz;
    if (begin) {
        GX_BeginLoadTex();
    }
    sz = t->size0 << 3;
    if (sz != 0) {
        GX_LoadTex((u8 *)t + t->ofs0, (t->key0 & 0xffff) << 3, sz);
        t->flags0 |= 1;
    }
    sz = t->size1 << 3;
    if (sz != 0) {
        u32 addr = (t->key1 & 0xffff) << 3;
        u32 idx = t->ofsIdx;
        GX_LoadTex((u8 *)t + t->ofs1, addr, sz);
        GX_LoadTex((u8 *)t + idx, 0x20000 + ((addr & 0x1ffff) >> 1) + ((addr & 0x40000) >> 2), sz >> 1);
        t->flags1 |= 1;
    }
    if (begin) {
        GX_EndLoadTex();
    }
}

#pragma thumb reset
