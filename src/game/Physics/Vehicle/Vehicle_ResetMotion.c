#include <nitro/types.h>
typedef struct { fx32 x, y, z; } VecFx32;
typedef struct { u32 w[9]; } UnkStruct_0201892c_blk;
typedef struct {
    u32 f0;
    VecFx32 pos;
    UnkStruct_0201892c_blk m10;
    u8 pad34[0x50 - 0x34];
    VecFx32 v50;
    VecFx32 v5c;
    u8 pad68[0x98 - 0x68];
    VecFx32 hist[4];
    VecFx32 vc8;
    u8 bd4;
    u8 padd5[3];
    UnkStruct_0201892c_blk md8;
    u8 padfc[0x124 - 0xfc];
    u32 f124;
    u8 pad128[0x138 - 0x128];
    u8 b138;
    u8 pad139[0x1cc - 0x139];
    u8 b1cc;
} UnkStruct_0201892c;

static inline void VecCopy(VecFx32 *d, const VecFx32 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

#pragma thumb on
void Vehicle_ResetMotion(UnkStruct_0201892c *p) {
    int i;
    VecCopy(&p->vc8, &p->pos);
    VecCopy(&p->v5c, &p->pos);
    VecCopy(&p->v50, &p->pos);
    p->md8 = p->m10;
    p->b1cc = 0;
    p->f124 = 0;
    p->bd4 = 1;
    p->b138 = 0;
    for (i = 0; i < 4; i++) {
        VecCopy(&p->hist[i], &p->pos);
    }
}
#pragma thumb reset
