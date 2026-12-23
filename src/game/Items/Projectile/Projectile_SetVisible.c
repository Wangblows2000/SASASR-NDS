#include <nitro/types.h>
typedef struct { s32 id; u8 pad4[8]; s32 fc; u8 pad10[0x18]; } UnkStruct_02104b00;
typedef struct { u8 pad0[4]; u8 b4; u8 pad5[0x1a0 - 5]; s32 f1a0; } UnkStruct_0201cec4_sub;
typedef struct {
    u8 pad0[0x40];
    void *f40;
    u8 pad44[0x14];
    void *f58;
    u8 f5c[0x10];
    UnkStruct_0201cec4_sub *f6c;
    u8 b70;
    u8 pad71[0xa0 - 0x71];
    s32 fa0;
    u8 pada4[0xd0 - 0xa4];
    s32 fd0;
} UnkStruct_0201cec4;
extern UnkStruct_02104b00 sProjectileTypes[];
extern void *gAssetCache;
void Entity_SetVisible(UnkStruct_0201cec4 *p, int v);
void Model_DetachAnim(void *a, void *b);
void AssetCache_Release(void *a, void *b);

#pragma thumb on
void Projectile_SetVisible(UnkStruct_0201cec4 *p, int v) {
    UnkStruct_02104b00 *e;
    s32 id;
    int i;
    if (p->fa0 == 9) p->b70 = v;
    Entity_SetVisible(p, v);
    id = p->fa0;
    for (i = 0; i < 0x15; i++) {
        if (id == sProjectileTypes[(u32)i].id) {
            e = &sProjectileTypes[i];
            goto found;
        }
    }
    e = NULL;
found:
    if (e->fc > 0) {
        p->f6c->b4 = v;
        p->f6c->f1a0 = e->fc;
    } else {
        p->f6c->b4 = 0;
    }
    if (v == 0 && p->fd0 >= 0) {
        Model_DetachAnim(p->f40, p->f5c);
        if (p->f58 != NULL) AssetCache_Release(gAssetCache, p->f58);
        p->f58 = NULL;
        p->fd0 = -1;
    }
}
#pragma thumb reset
