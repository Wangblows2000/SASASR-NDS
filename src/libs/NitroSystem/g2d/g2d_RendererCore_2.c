#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/g2d/g2d_CellTransferManager.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkImg_020c436c UnkImg_020c436c;

struct UnkImg_020c436c {
    u8 pad0[0x20];
    u32 attr;
};

#pragma thumb on

void DrawCellToSurface3D_(const NNSG2dRndCoreSurface *cbs, const UnkCell_020c422c *cell) {
    u16 i;
    BGSizeEntry *oam = (BGSizeEntry *)&pTheInstance_->currentOam;
    for (i = 0; i < cell->n; i++) {
        pTheInstance_->bDrawEnable = TRUE;
        {
            const BGSizeEntry *src = &cell->oams[i];
            oam->width = src->width;
            oam->height = src->height;
            oam->sizeCode = src->sizeCode;
        }
        if (cbs->pBeforeDrawOamBackFunc != 0) {
            cbs->pBeforeDrawOamBackFunc(pTheInstance_, (const NNSG2dCellData *)cell, i);
        }
        if (pTheInstance_->bDrawEnable) {
            DrawOamToSurface3D_((UnkOam_020c409c *)oam);
        }
        if (cbs->pAfterDrawOamBackFunc != 0) {
            cbs->pAfterDrawOamBackFunc(pTheInstance_, (const NNSG2dCellData *)cell, i);
        }
    }
}

void NNS_G2dInitRndCore(u8 *p0) {
    MIi_CpuClear16(0, p0, 0x70);
    *(u32 *)((u8 *)p0 + 0x4) = 2;
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    *(u32 *)((u8 *)p0 + 0x30) = 1;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
}

void NNS_G2dSetRndCoreImageProxy(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
    *(u32 *)((u8 *)p0 + 0xc) = p2;
}

void NNS_G2dSetRndCoreOamRegisterFunc(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x1c) = p1;
    *(u32 *)((u8 *)p0 + 0x20) = p2;
}

void NNS_G2dSetRndCoreCurrentMtx3D(const MtxFx32 *mtx) {
    NNSG2dRndCoreInstance *r = pTheInstance_;
    r->pCurrentMtx = mtx;
    r->mtxFor3DSoftSprite.m[0][0] = mtx->_00;
    r->mtxFor3DSoftSprite.m[0][1] = mtx->_01;
    r->mtxFor3DSoftSprite.m[0][2] = 0;
    r->mtxFor3DSoftSprite.m[1][0] = mtx->_10;
    r->mtxFor3DSoftSprite.m[1][1] = mtx->_11;
    r->mtxFor3DSoftSprite.m[1][2] = 0;
    r->mtxFor3DSoftSprite.m[2][0] = 0;
    r->mtxFor3DSoftSprite.m[2][1] = 0;
    r->mtxFor3DSoftSprite.m[2][2] = 0x1000;
    r->mtxFor3DSoftSprite.m[3][0] = mtx->_20;
    r->mtxFor3DSoftSprite.m[3][1] = mtx->_21;
    r->mtxFor3DSoftSprite.m[3][2] = r->zFor3DSoftSprite;
}

void NNS_G2dSetRndCoreCurrentMtx2D(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)&pTheInstance_);
    *(u32 *)((u8 *)t0 + 0x2c) = p0;
    *(u32 *)((u8 *)t0 + 0x28) = p1;
}

void NNS_G2dSetRndCore3DSoftSpriteZvalue(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x34) = p1;
}

void NNS_G2dSetRndCoreSurface(u8 *p0, s32 p1) {
    *(u32 *)p0 = p1;
}

BOOL NNS_G2dIsRndCoreFlipH(NNSG2dRndCoreInstance *p) {
    return (p->flipFlag & 1) ? TRUE : FALSE;
}

s32 NNS_G2dIsRndCoreFlipV(u8 *p0) {
    if ((2 & *(u32 *)((u8 *)p0 + 0x24)) != 0) {
        return 1;
    }
    return 0;
}

void NNS_G2dSetRndCoreFlipMode(UnkStruct_020c4340 *o, BOOL a, BOOL b) {
    if (a) {
        o->flags |= 1;
    } else {
        o->flags &= ~1;
    }
    if (b) {
        o->flags |= 2;
    } else {
        o->flags &= ~2;
    }
}

void NNS_G2dRndCoreBeginRendering(NNSG2dRendererInstance *r) {
    u32 key;
    (*(NNSG2dRendererInstance * *)&pTheInstance_) = r;
    key = r->rendererCore.pCurrentTargetSurface->type;
    if (key == 0) {
        UnkImg_020c436c *img;
        void *pltt;
        u32 loc;
        *(vu32 *)0x04000440 = 0;
        *(vu32 *)0x04000444 = 0;
        {
            s32 y = -r->rendererCore.pCurrentTargetSurface->viewRect.posY;
            s32 x = -r->rendererCore.pCurrentTargetSurface->viewRect.posX;
            *(vu32 *)0x04000470 = x;
            *(vu32 *)0x04000470 = y;
            *(vu32 *)0x04000470 = 0;
        }
        *(vu32 *)0x04000440 = 1;
        img = (UnkImg_020c436c *)(*(NNSG2dRendererInstance * *)&pTheInstance_)->rendererCore.pImgProxy;
        loc = 0;
        if (NNS_G2dIsImageReadyToUse((s32)img, 0)) {
            loc = ((u32 (*)(UnkImg_020c436c *, u32))NNS_G2dGetImageLocation)(img, 0);
        }
        r->rendererCore.curr3DSurfTexBase = loc;
        pltt = (void *)(*(NNSG2dRendererInstance * *)&pTheInstance_)->rendererCore.pPltProxy;
        loc = 0;
        if (NNS_G2dIsImagePaletteReadyToUse((s32)pltt, 0)) {
            loc = NNS_G2dGetImagePaletteLocation((s32)pltt, 0);
        }
        r->rendererCore.curr3DSurfPlttBase = loc;
    } else {
        UnkImg_020c436c *img = (UnkImg_020c436c *)r->rendererCore.pImgProxy;
        u32 off;
        if (NNS_G2dIsImageReadyToUse((s32)img, key)) {
            off = ((u32 (*)(UnkImg_020c436c *, u32))NNS_G2dGetImageLocation)(img, key) >> (((s32)(img->attr & 0x700000) >> 20) + 5);
        } else {
            off = 0;
        }
        (*(NNSG2dRendererInstance * *)&pTheInstance_)->rendererCore.curr2DSurfCharBase = off;
    }
}

void NNS_G2dRndCoreEndRendering(void) {
    s32 t0 = *(u32 *)((u8 *)&pTheInstance_);
    if (*(u32 *)((u8 *)*(u32 *)*(u32 *)((u8 *)&pTheInstance_) + 0x14) == 0) {
        *(volatile u32 *)0x4000440 = 0;
        *(volatile u32 *)0x4000448 = 1;
        *(volatile u32 *)0x4000440 = 1;
    } else {
        *(u32 *)((u8 *)t0 + 0x10) = 0;
        *(u32 *)((u8 *)*(u32 *)((u8 *)&pTheInstance_) + 0x2c) = 0;
        *(u32 *)((u8 *)*(u32 *)((u8 *)&pTheInstance_) + 0x28) = 0;
    }
    *(u32 *)((u8 *)&pTheInstance_) = 0;
}

void NNS_G2dRndCoreDrawCell(const void *cell) {
    NNSG2dRndCoreSurface *cbs = pTheInstance_->pCurrentTargetSurface;
    if (cbs->bActive) {
        pTheInstance_->bDrawEnable = TRUE;
        if (cbs->pBeforeDrawCellBackFunc != 0) {
            cbs->pBeforeDrawCellBackFunc(pTheInstance_, cell);
        }
        if (pTheInstance_->bDrawEnable) {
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
        if (cbs->pAfterDrawCellBackFunc != 0) {
            cbs->pAfterDrawCellBackFunc(pTheInstance_, cell);
        }
    }
}

void NNS_G2dRndCoreDrawCellVramTransfer(const void *cell, s32 handle) {
    NNSG2dRndCoreSurface *cbs = pTheInstance_->pCurrentTargetSurface;
    if (cbs->bActive) {
        pTheInstance_->bDrawEnable = TRUE;
        if (cbs->pBeforeDrawCellBackFunc != 0) {
            cbs->pBeforeDrawCellBackFunc(pTheInstance_, cell);
        }
        if (pTheInstance_->bDrawEnable) {
            if (handle != -1) {
                u32 type = cbs->type;
                NNSG2dCellTransferState *obj = (NNSG2dCellTransferState *)NNSi_G2dGetCellTransferState(handle);
                obj->bDrawn = (obj->bDrawn & ~(1 << type)) | (1 << type);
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
        if (cbs->pAfterDrawCellBackFunc != 0) {
            cbs->pAfterDrawCellBackFunc(pTheInstance_, cell);
        }
    }
}

#pragma thumb reset

