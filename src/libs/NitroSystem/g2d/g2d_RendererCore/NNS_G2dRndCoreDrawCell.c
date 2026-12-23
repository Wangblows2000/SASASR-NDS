#include <nitro/types.h>

#pragma thumb on

struct UnkRnd_020c444c;

typedef void (*UnkCbFn_020c444c)(struct UnkRnd_020c444c *r, const void *cell);

typedef struct UnkCbs_020c444c {
    u8 pad0[0x10];
    BOOL enabled;
    u32 type;
    UnkCbFn_020c444c pre;
    UnkCbFn_020c444c post;
} UnkCbs_020c444c;

typedef struct UnkRnd_020c444c {
    UnkCbs_020c444c *cbs;
    u8 pad4[0x2c];
    BOOL draw;
} UnkRnd_020c444c;

extern UnkRnd_020c444c *pTheInstance_;
void DrawCellToSurface3D_(const UnkCbs_020c444c *cbs, const void *cell);
void DrawCellToSurface2D_(const UnkCbs_020c444c *cbs, const void *cell);

void NNS_G2dRndCoreDrawCell(const void *cell) {
    UnkCbs_020c444c *cbs = pTheInstance_->cbs;
    if (cbs->enabled) {
        pTheInstance_->draw = TRUE;
        if (cbs->pre != 0) {
            cbs->pre(pTheInstance_, cell);
        }
        if (pTheInstance_->draw) {
            switch (cbs->type) {
            case 0:
                DrawCellToSurface3D_(cbs, cell);
                break;
            case 1:
            case 2:
                DrawCellToSurface2D_(cbs, cell);
                break;
            case 3:
                break;
            }
        }
        if (cbs->post != 0) {
            cbs->post(pTheInstance_, cell);
        }
    }
}

#pragma thumb reset
