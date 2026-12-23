#include <nitro/types.h>

#pragma thumb on

typedef struct UnkOam_020c422c {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} UnkOam_020c422c;

typedef struct UnkCell_020c422c {
    u16 n;
    u16 pad;
    UnkOam_020c422c *oams;
} UnkCell_020c422c;

typedef struct UnkRnd_020c422c {
    u8 pad0[0x30];
    BOOL draw;
    u8 pad34[4];
    UnkOam_020c422c oam;
} UnkRnd_020c422c;

typedef void (*UnkCbFn_020c422c)(UnkRnd_020c422c *r, const UnkCell_020c422c *cell, u16 idx);

typedef struct UnkCbs_020c422c {
    u8 pad0[0x20];
    UnkCbFn_020c422c pre;
    UnkCbFn_020c422c post;
} UnkCbs_020c422c;

extern UnkRnd_020c422c *pTheInstance_;
void DrawOamToSurface3D_(UnkOam_020c422c *oam);

void DrawCellToSurface3D_(const UnkCbs_020c422c *cbs, const UnkCell_020c422c *cell) {
    u16 i;
    UnkOam_020c422c *oam = &pTheInstance_->oam;
    for (i = 0; i < cell->n; i++) {
        pTheInstance_->draw = TRUE;
        {
            const UnkOam_020c422c *src = &cell->oams[i];
            oam->attr0 = src->attr0;
            oam->attr1 = src->attr1;
            oam->attr2 = src->attr2;
        }
        if (cbs->pre != 0) {
            cbs->pre(pTheInstance_, cell, i);
        }
        if (pTheInstance_->draw) {
            DrawOamToSurface3D_(oam);
        }
        if (cbs->post != 0) {
            cbs->post(pTheInstance_, cell, i);
        }
    }
}

#pragma thumb reset
