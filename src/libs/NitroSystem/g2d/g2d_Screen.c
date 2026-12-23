#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Screen.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/g2d/g2d_CharCanvas.h"
#include "libs/NitroSystem/g2d/g2di_BGManipulator.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#else
#define DC_VRAM_RANGE(addr, size) ((void *)(addr))
#endif

#pragma thumb on

const BGSizeEntry *SelectBGSize(const BGSizeEntry *tab, s32 w, s32 h) {
    int i;
    for (i = 0; i < 4; i++) {
        if (w <= tab[i].width && h <= tab[i].height) {
            return &tab[i];
        }
    }
    return &tab[3];
}

void ChangeBGModeByTableMain(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + (7 & *(volatile u32 *)DSREG(0x4000000)));
    s32 v1 = 8;
    if ((8 & *(volatile u32 *)DSREG(0x4000000)) != 0) {
        v1 = 1;
    } else {
        v1 = 0;
    }
    s32 v2 = 1;
    if (v1 == 0) {
        v2 = 0;
    }
    s32 v3 = t0;
    if (t0 >= 8) {
        v3 = (v3 - 0x8);
    }
    GX_SetGraphicsMode(1, v3, v2);
}

void ChangeBGModeByTableSub(s32 p0) {
    s32 t0 = *(u8 *)((u8 *)p0 + (7 & *(volatile u32 *)DSREG(0x4001000)));
    s32 v1 = t0;
    if (t0 >= 8) {
        v1 = (v1 - 0x8);
    }
    GXS_SetGraphicsMode(v1);
}

void LoadBGPlttToExtendedPltt(s32 slot, const UnkPal_020c321c *pal, const UnkCmp_020c321c *cmp)
{
    void (*begin)(void);
    void (*end)(void);
    void (*load)(const void *, u32, u32);
    u32 offset;
    s32 n;
    s32 i;
    u32 sz;

    offset = slot << 13;
    DC_FlushRange(pal->data, pal->size);
    if (slot <= 3) {
        begin = GX_BeginLoadBGExtPltt;
        end = GX_EndLoadBGExtPltt;
        load = GX_LoadBGExtPltt;
    } else {
        offset -= 0x8000;
        begin = GXS_BeginLoadBGExtPltt;
        end = GXS_EndLoadBGExtPltt;
        load = GXS_LoadBGExtPltt;
    }
    if (cmp != NULL) {
        switch (pal->fmt) {
        case 3:
            sz = 0x20;
            break;
        case 4:
            sz = 0x200;
            break;
        default:
            sz = 0;
            break;
        }
        n = cmp->num;
        for (i = 0; i < n; i++) {
            u32 idx = cmp->idx[i];
            const u8 *src = (u8 *)pal->data + sz * i;
            begin();
            load(src, offset + sz * idx, sz);
            end();
        }
    } else {
        begin();
        load(pal->data, offset, pal->size);
        end();
    }
}
#pragma thumb reset

static inline u32 GetDmaNo_020c32f0(void)
{
    u32 n = (*(u32 *)GXi_DmaId);
    if (n > 3) {
        n = (u32)-1;
    }
    return n;
}

static inline void Copy_020c32f0(const void *src, void *dst, u32 size)
{
    u32 dma = GetDmaNo_020c32f0();
    if (dma != (u32)-1) {
        MIi_DmaCopy16(dma, (u32)src, (u32)dst, size, TRUE);
    } else {
        MIi_CpuCopy16(src, dst, size);
    }
}

#pragma thumb on
void LoadBGPlttToNormalPltt(s32 slot, const UnkPal_020c32f0 *pal, const UnkCmp_020c32f0 *cmp)
{
    u8 *dst;
    s32 i;
    u32 sz;
    s32 n;

    DC_FlushRange(pal->data, pal->size);
    if (slot <= 3) {
        dst = (u8 *)DC_VRAM_RANGE(0x05000000, 0x200);
    } else {
        dst = (u8 *)DC_VRAM_RANGE(0x05000400, 0x200);
    }
    if (cmp != NULL) {
        switch (pal->fmt) {
        case 3:
            sz = 0x20;
            break;
        case 4:
            sz = 0x200;
            break;
        default:
            sz = 0;
            break;
        }
        n = cmp->num;
        for (i = 0; i < n; i++) {
            Copy_020c32f0((u8 *)pal->data + sz * i, dst + cmp->idx[i] * sz, sz);
        }
    } else {
        u32 dma = GetDmaNo_020c32f0();
        u32 size = pal->size;
        const void *src = pal->data;
        if (dma != (u32)-1) {
            MIi_DmaCopy16(dma, (u32)src, (u32)dst, size, TRUE);
        } else {
            MIi_CpuCopy16(src, dst, size);
        }
    }
}

s32 GetBGExtPlttSlot(s32 p0) {
    s32 t0 = *(u16 *)((u8 *)kBGExtPlttCntOffset_g2d_Screen + ((s32)p0 << 1));
    s32 v1 = (s32)p0;
    if (t0 != 0) {
        s32 v2 = v1;
        if ((((u32)0x4000000 >> 0xd) & *(u16 *)((u8 *)t0 + DSREG(0x4000000))) != 0) {
            v2 = (v2 + 0x2);
        }
        v1 = v2;
    }
    return v1;
}

void SetBGnControlToText(s32 bg, u32 size, u32 color, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    u32 sub = bg & 3;
    BOOL ext = FALSE;
    if (bg <= 3) {
        u32 mode = GX_GetBankForBGExtPltt();
        if (mode != 0x20 && mode != 0x10 && mode != 0x60) {
            ext = TRUE;
        }
        ChangeBGModeByTableMain((s32)&kBGModeTableText_g2d_Screen[sub]);
    } else {
        ChangeBGModeByTableSub((s32)&kBGModeTableText_g2d_Screen[sub]);
    }
    reg = (vu16 *)DSREG((u32)kBGnCntAddr_g2di_BGManipulator[bg]);
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (ext << 13) | (color << 7)) | (*reg & 0x43);
}

void SetBGnControlToAffine(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    if (bg <= 3) {
        ChangeBGModeByTableMain((s32)&kBGModeTableAffine_g2d_Screen[bg - 2]);
    } else {
        ChangeBGModeByTableSub((s32)&kBGModeTableAffine_g2d_Screen[bg - 6]);
    }
    reg = (vu16 *)DSREG((u32)kBGnCntAddr_g2di_BGManipulator[bg]);
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (area << 13)) | (*reg & 0x43);
}

void SetBGnControlTo256x16Pltt(s32 bg, u32 size, u32 area, u32 scrBase, u32 chrBase) {
    vu16 *reg;
    if (bg <= 3) {
        ChangeBGModeByTableMain((s32)&kBGModeTable256x16Pltt_g2d_Screen[bg - 2]);
    } else {
        ChangeBGModeByTableSub((s32)&kBGModeTable256x16Pltt_g2d_Screen[bg - 6]);
    }
    reg = (vu16 *)DSREG((u32)kBGnCntAddr_g2di_BGManipulator[bg]);
    *reg = (u16)((size << 14) | (scrBase << 8) | (chrBase << 2) | (area << 13)) | (*reg & 0x43);
}

void BGAutoControlText(s32 bg, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    SetBGnControlToText(bg, SelectBGSize(kBGSizesText_g2d_Screen, w, h)->sizeCode, color, scrBase, chrBase);
}

void BGAutoControlAffine(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    SetBGnControlToAffine(bg, SelectBGSize(kBGSizesAffine_g2d_Screen, w, h)->sizeCode, sBGAreaOver_g2d_Screen, scrBase, chrBase);
}

void BGAutoControl256x16Pltt(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    SetBGnControlTo256x16Pltt(bg, SelectBGSize(kBGSizes256x16Pltt_g2d_Screen, w, h)->sizeCode, sBGAreaOver_g2d_Screen, scrBase, chrBase);
}

void LoadBGPltt(s32 p0, s32 p1, s32 p2, s32 p3) {
    if ((s32)p1 != 0) {
        s32 t0 = GetBGExtPlttSlot(p0);
        LoadBGPlttToExtendedPltt(t0, (const UnkPal_020c321c *)p2, (const UnkCmp_020c321c *)p3);
        return;
    }
    LoadBGPlttToNormalPltt(p0, (const UnkPal_020c32f0 *)p2, (const UnkCmp_020c32f0 *)p3);
}

void LoadScreenPltt(s32 bg, const u32 *p, const UnkHdr_020c35b4 *h, u32 p3) {
    if (h->unk6 == 0 && h->unk4 == 1) {
        BOOL ext;
        if (bg <= 3) {
            ext = (*(vu32 *)DSREG(0x04000000) & 0x40000000) ? TRUE : FALSE;
        } else {
            ext = (*(vu32 *)DSREG(0x04001000) & 0x40000000) ? TRUE : FALSE;
        }
        LoadBGPltt(bg, ext, (s32)p, p3);
    } else {
        LoadBGPltt(bg, (*p == 3 || h->unk6 == 1) ? FALSE : TRUE, (s32)p, p3);
    }
}

static inline u32 GetDmaNo(void) {
    u32 n = (*(u32 *)GXi_DmaId);
    if (n > 3) {
        n = (u32)-1;
    }
    return n;
}

static inline void LoadChar(s32 bg, const void *src, u32 offset, u32 size) {
    u8 *dst;
    u32 base;
    u32 vram;
    u32 dma;
    base = ((*(vu16 *)DSREG((u32)kBGnCntAddr_g2di_BGManipulator[bg]) & 0x3c) >> 2) << 14;
    if (bg <= 3) {
        vram = (((*(vu32 *)DSREG(0x04000000) & 0x07000000) >> 24) << 16) + 0x06000000;
    } else {
        vram = 0x06200000;
    }
    dst = (u8 *)DC_VRAM_RANGE(base + vram + offset, size) - offset;
    dma = GetDmaNo();
    if (dma != (u32)-1) {
        MIi_DmaCopy16(dma, (u32)src, (u32)(dst + offset), size, TRUE);
    } else {
        MIi_CpuCopy16(src, dst + offset, size);
    }
}

void LoadBGCharacter(s32 bg, const NNSG2dCharCanvas *chr, const NNSG2dCharacterPosInfo *pos) {
    u32 offset = 0;
    if (pos != 0) {
        u32 n = pos->srcPosY * pos->srcW;
        offset = n * (chr->areaWidth == 4 ? 0x40 : 0x20);
    }
    DC_FlushRange(chr->vtable, chr->param);
    LoadChar(bg, chr->vtable, offset, chr->param);
}

void LoadBGScreen(s32 bg, const NNSG3dResMatData *scr) {
    s32 bw;
    s32 bh;
    u32 base;
    u32 vram;
    s32 w;
    s32 h;
    base = ((*(vu16 *)DSREG((u32)kBGnCntAddr_g2di_BGManipulator[bg]) & 0x1f00) >> 8) << 11;
    if (bg <= 3) {
        vram = (((*(vu32 *)DSREG(0x04000000) & 0x38000000) >> 27) << 16) + 0x06000000;
    } else {
        vram = 0x06200000;
    }
    w = (u32)scr->itemTag >> 3;
    h = (u32)scr->size >> 3;
    NNSi_G2dBGGetCharSize(&bw, &bh, bg);
    if (bw <= w) {
        w = bw;
    }
    if (bh <= h) {
        h = bh;
    }
    DC_FlushRange(((u8 *)&scr->polyAttr), scr->specEmi);
    NNS_G2dBGLoadScreenRect(DC_VRAM_RANGE(base + vram, 0x2000), (const NNSG3dResMat *)scr, 0, 0, 0, 0, bw, bh, w, h);
}

void BGAutoControl(s32 bg, s32 type, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    switch (type) {
    case 0:
        BGAutoControlText(bg, color, w, h, scrBase, chrBase);
        break;
    case 1:
        BGAutoControlAffine(bg, w, h, scrBase, chrBase);
        break;
    case 2:
        BGAutoControl256x16Pltt(bg, w, h, scrBase, chrBase);
        break;
    }
}

#pragma thumb reset

static inline s32 ScrIdx_020c3788(s32 x, s32 y, s32 w, s32 h)
{
    s32 hb = h / 32;
    s32 bx = x / 32;
    s32 by = y / 32;
    s32 ox = x % 32;
    s32 oy = y % 32;
    s32 bw = (bx == w / 32) ? w % 32 : 32;
    s32 bh = (by == hb) ? h % 32 : 32;
    return 32 * w * by + 32 * bh * bx + bw * oy + ox;
}

#pragma thumb on
void CopyScreenRectText(u16 *dst, const NNSG3dResMat *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h)
{
    s32 xEnd = sx + w;
    s32 yEnd = sy + h;
    s32 sw = src->ofsDictTexToMatList / 8;
    s32 sh = src->ofsDictPlttToMatList / 8;
    const u16 *data = ((u16 *)&src->dict.node);
    s32 x, y, ddx, ddy;

    for (y = sy, ddy = dy; y < yEnd; y++, ddy++) {
        for (x = sx, ddx = dx; x < xEnd; x++, ddx++) {
            const u16 *sp = data + ScrIdx_020c3788(x, y, sw, sh);

            dst[ScrIdx_020c3788(ddx, ddy, dw, dh)] = *sp;
        }
    }
}

void CopyScreenRectAffine(u8 *dst, const NNSG3dResMat *scr, s32 sx, s32 sy, s32 dx, s32 dy, s32 dstW, s32 w, s32 h) {
    s32 i; s32 end; u32 len; u32 srcW; const u8 *src; u8 *dp;
    end = sy + h; srcW = (u32)scr->ofsDictTexToMatList >> 3; len = w;
    src = ((u8 *)&scr->dict.node) + (sx + sy * srcW); dp = dst + (dx + dy * dstW);
    for (i = sy; i < end; i++) { MI_CpuCopy8(src, dp, len); src += srcW; dp += (u32)dstW; }
}

void CopyScreenRect256x16Pltt(u16 *dst, const NNSG3dResMat *scr, s32 sx, s32 sy, s32 dx, s32 dy, s32 dstW, s32 w, s32 h) {
    s32 i;
    s32 end;
    u32 len;
    u32 srcW;
    const u16 *src;
    u16 *dp;
    end = sy + h;
    srcW = (u32)scr->ofsDictTexToMatList >> 3;
    len = w * 2;
    src = ((u16 *)&scr->dict.node) + (sx + sy * srcW);
    dp = dst + (dx + dy * dstW);
    for (i = sy; i < end; i++) {
        MIi_CpuCopy16(src, dp, len);
        src += srcW;
        dp += dstW;
    }
}

void NNS_G2dBGLoadElementsEx(s32 bg, const void *scr, const void *chr, const u32 *cfg, const void *pos, u32 p5) {
    if (cfg != 0 && scr != 0) {
        LoadScreenPltt(bg, cfg, scr, p5);
    }
    if (chr != 0) {
        LoadBGCharacter(bg, chr, pos);
    }
    if (scr != 0) {
        LoadBGScreen(bg, scr);
    }
}

void NNS_G2dBGSetup(s32 bg, const UnkHdr_020c3a40 *hdr, const void *chr, const u32 *cfg, const void *pos, u32 p5, u32 scrBase, u32 chrBase) {
    BOOL color = FALSE;
    if (hdr->color != 0) {
        color = TRUE;
    }
    BGAutoControl(bg, hdr->type, color, hdr->w, hdr->h, scrBase, chrBase);
    NNS_G2dBGLoadElementsEx(bg, hdr, chr, cfg, pos, p5);
}

void NNS_G2dBGLoadScreenRect(void *dst, const NNSG3dResMat *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h)
{
    if (dx < 0) {
        s32 d = -dx;
        sx += d;
        w -= d;
        dx = 0;
    }
    if (dy < 0) {
        s32 d = -dy;
        sy += d;
        h -= d;
        dy = 0;
    }
    if (dx + w > dw) {
        w -= dx + w - dw;
    }
    if (dy + h > dh) {
        h -= dy + h - dh;
    }
    if (sx < 0) {
        s32 d = -sx;
        dx += d;
        w -= d;
        sx = 0;
    }
    if (sy < 0) {
        s32 d = -sy;
        dy += d;
        h -= d;
        sy = 0;
    }
    if (sx + w > (s32)((u32)src->ofsDictTexToMatList >> 3)) {
        w -= sx + w - (s32)((u32)src->ofsDictTexToMatList >> 3);
    }
    if (sy + h > (s32)((u32)src->ofsDictPlttToMatList >> 3)) {
        h -= sy + h - (s32)((u32)src->ofsDictPlttToMatList >> 3);
    }
    if (w > 0 && h > 0) {
        switch (src->dict.sizeDictBlk) {
        case 0:
            CopyScreenRectText(dst, src, sx, sy, dx, dy, dw, dh, w, h);
            break;
        case 1:
            CopyScreenRectAffine(dst, src, sx, sy, dx, dy, dw, w, h);
            break;
        case 2:
            CopyScreenRect256x16Pltt(dst, src, sx, sy, dx, dy, dw, w, h);
            break;
        }
    }
}
#pragma thumb reset

