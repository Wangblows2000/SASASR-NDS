#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_OAM.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"

typedef struct Aff_020c1898 Aff_020c1898;

struct Aff_020c1898 { u16 a[16]; };

#pragma thumb on

static inline void LoadOam(u32 type, u16 offs, void *src, u16 size) {
    DC_FlushRange(src, size);
    switch (type) {
    case 0:
        ((void (*)(void *, u32, u32))GX_LoadOAM)(src, offs, size);
        break;
    case 1:
        ((void (*)(void *, u32, u32))GXS_LoadOAM)(src, offs, size);
        break;
    }
}

static inline BOOL IsAffineValid(NNSG2dOamManagerInstance *p) {
    return p->manageAreaAffine.currentIdx <= p->manageAreaAffine.toIdx + 1 && p->manageAreaAffine.fromIdx <= p->manageAreaAffine.toIdx;
}

void NNS_G2dApplyOamManagerToHW(NNSG2dOamManagerInstance *p) {
    CopyFunc fn;
    u16 j;
    u16 count2;
    u16 offs;
    u8 *base;
    u16 i;
    u16 count;
    if (p->bFastTransferEnable != 0) {
        LoadOam(p->type, (u16)(p->manageAreaOam.fromIdx * 8), &oamCache_[p->type].oam[p->manageAreaOam.fromIdx], (u16)((p->manageAreaOam.toIdx - p->manageAreaOam.fromIdx + 1) * 8));
    } else {
        base = (u8 *)&oamCache_[p->type].oam[p->manageAreaOam.fromIdx];
        count = p->manageAreaOam.toIdx - p->manageAreaOam.fromIdx + 1;
        offs = p->manageAreaOam.fromIdx * 8;
        fn = funcTbl_g2d_OAM[p->type];
        for (i = 0; i < count; i++) {
            fn(base, offs, 6);
            offs += 8;
            base += 8;
        }
        if (IsAffineValid(p)) {
            u16 offs2;
            u8 *base2;
            base2 = (u8 *)&((Aff_020c1898 *)oamCache_[p->type].oam)[p->manageAreaAffine.fromIdx];
            count2 = ((u16 *)p)[6] - p->manageAreaAffine.fromIdx + 1;
            offs2 = p->manageAreaAffine.fromIdx * 32;
            fn = funcTbl_g2d_OAM[p->type];
            for (j = 0; j < count2; j++) {
                fn(base2 + 6, offs2 + 6, 2);
                fn(base2 + 14, offs2 + 14, 2);
                fn(base2 + 22, offs2 + 22, 2);
                fn(base2 + 30, offs2 + 30, 2);
                offs2 += 32;
                base2 += 32;
            }
        }
    }
}

#pragma opt_propagation off

static inline u8 *GetOamBuf(u32 idx) { return (u8 *)oamCache_[idx].oam; }

static inline u32 W69_Size(NNSG2dOamManagerInstance *h) {
    BOOL ok = FALSE;
    if (h->manageAreaOam.currentIdx <= h->manageAreaOam.toIdx + 1 && h->manageAreaOam.fromIdx <= h->manageAreaOam.toIdx) ok = TRUE;
    if (ok) return (u16)(h->manageAreaOam.toIdx - h->manageAreaOam.fromIdx + 1) * 8;
    return 0;
}

static inline u32 W69_Dma(void) {
    u32 ch = (*(u32 *)GXi_DmaId);
    if (ch > 3) ch = (u32)-1;
    return ch;
}

void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *h) {
    if (h->bFastTransferEnable) {
        u32 size = W69_Size(h);
        u8 *oam = GetOamBuf(h->type);
        u32 off = h->manageAreaOam.fromIdx * 8;
        u32 ch;
        DC_InvalidateRange(oam + off, size);
        ch = W69_Dma();
        if (ch != (u32)-1) {
            MIi_DmaFill32(ch, (u32)(oam + off), 0xc0, size, 1);
        } else {
            MIi_CpuClear32(0xc0, oam + off, size);
        }
    } else {
        u16 s = h->manageAreaOam.fromIdx;
        u16 *p = (u16 *)(GetOamBuf(h->type) + s * 8);
        u16 n = h->manageAreaOam.toIdx - h->manageAreaOam.fromIdx + 1;
        u16 i;
        i = 0;
        if (n != 0) {
            do {
                *p = 0xc0;
                p += 4;
            } while (++i < n);
        }
    }
    h->manageAreaOam.currentIdx = h->manageAreaOam.fromIdx;
    h->manageAreaAffine.currentIdx = h->manageAreaAffine.fromIdx;
}

#pragma thumb reset
#pragma opt_propagation reset

