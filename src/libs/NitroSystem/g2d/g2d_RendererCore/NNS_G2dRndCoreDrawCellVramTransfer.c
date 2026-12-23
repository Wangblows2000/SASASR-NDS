#include <nitro/types.h>

#pragma thumb on

struct UnkRnd_020c44b8;

typedef void (*UnkCbFn_020c44b8)(struct UnkRnd_020c44b8 *r, const void *cell);

typedef struct UnkCbs_020c44b8 {
    u8 pad0[0x10];
    BOOL enabled;
    u32 type;
    UnkCbFn_020c44b8 pre;
    UnkCbFn_020c44b8 post;
} UnkCbs_020c44b8;

typedef struct UnkRnd_020c44b8 {
    UnkCbs_020c44b8 *cbs;
    u8 pad4[0x2c];
    BOOL draw;
} UnkRnd_020c44b8;

extern UnkRnd_020c44b8 *pTheInstance_;
void DrawCellToSurface3D_(const UnkCbs_020c44b8 *cbs, const void *cell);
void DrawCellToSurface2D_(const UnkCbs_020c44b8 *cbs, const void *cell);

typedef struct UnkObj_020c44b8 {
    u8 pad0[0x20];
    u32 flags;
} UnkObj_020c44b8;

UnkObj_020c44b8 *NNSi_G2dGetCellTransferState(s32 handle);

void NNS_G2dRndCoreDrawCellVramTransfer(const void *cell, s32 handle) {
    UnkCbs_020c44b8 *cbs = pTheInstance_->cbs;
    if (cbs->enabled) {
        pTheInstance_->draw = TRUE;
        if (cbs->pre != 0) {
            cbs->pre(pTheInstance_, cell);
        }
        if (pTheInstance_->draw) {
            if (handle != -1) {
                u32 type = cbs->type;
                UnkObj_020c44b8 *obj = NNSi_G2dGetCellTransferState(handle);
                obj->flags = (obj->flags & ~(1 << type)) | (1 << type);
            }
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
