#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_load3d.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void GX_BeginLoadTex(void) {
    s32 t0 = ((s32 (*)())GX_ResetBankForTex)();
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x14) = t0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x4) = (*(u16 *)((u8 *)sTexStartAddrTable + (t0 * 6)) << 0xc);
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x18) = (*(u16 *)((u8 *)data_021027d2 + (t0 * 6)) << 0xc);
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x1c) = (*(u16 *)((u8 *)data_021027d4 + (t0 * 6)) << 0xc);
}

static inline void CopyFast(const void *src, void *dst, u32 size) {
    u32 dma = (*(u32 *)GXi_DmaId);
    if (dma != (u32)-1 && size > 0x30) {
        MIi_DmaCopy32(dma, (u32)src, (u32)dst, size, 1);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

static inline void Copy(const void *src, void *dst, u32 size) {
    u32 dma = (*(u32 *)GXi_DmaId);
    if (dma != (u32)-1) {
        MIi_DmaCopy32Async(dma, (u32)src, (u32)dst, size, 0, 0, 1);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

void GX_LoadTex(const void *src, u32 ofs, u32 size) {
    u8 *ext = (u8 *)(*(GxLoad3dStatics *)sTexLoad_gx_load3d).sTexLCDCBlk2;
    u8 *dst;

    if (ext == NULL) {
        dst = (u8 *)((*(GxLoad3dStatics *)sTexLoad_gx_load3d).sTexLCDCBlk1 + ofs);
    } else if (ofs + size < (*(GxLoad3dStatics *)sTexLoad_gx_load3d).sSzTexBlk1) {
        dst = (u8 *)((*(GxLoad3dStatics *)sTexLoad_gx_load3d).sTexLCDCBlk1 + ofs);
    } else if (ofs >= (*(GxLoad3dStatics *)sTexLoad_gx_load3d).sSzTexBlk1) {
        dst = ext + ofs - (*(GxLoad3dStatics *)sTexLoad_gx_load3d).sSzTexBlk1;
    } else {
        u32 n = (*(GxLoad3dStatics *)sTexLoad_gx_load3d).sSzTexBlk1 - ofs;
        CopyFast(src, (void *)((*(GxLoad3dStatics *)sTexLoad_gx_load3d).sTexLCDCBlk1 + ofs), n);
        Copy((const u8 *)src + n, ext, size - n);
        return;
    }
    Copy(src, dst, size);
}

void GX_EndLoadTex(void) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        ((s32 (*)())MI_WaitDma)(t0, -1);
    }
    GX_SetBankForTex(*(u32 *)((u8 *)sTexLoad_gx_load3d + 0x14));
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x1c) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x18) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x4) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x14) = 0;
}

void GX_BeginLoadTexPltt(void) {
    s32 t0 = ((s32 (*)())GX_ResetBankForTexPltt)();
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0xc) = t0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x8) = (*(u16 *)((u8 *)sTexPlttStartAddrTable + (((s32)t0 >> 4) << 1)) << 0xc);
}

void GX_LoadTexPltt(const void *src, u32 offset, u32 size) {
    u32 base = (*(W47_VramSlot *)sTexLoad_gx_load3d).base;
    if ((*(u32 *)GXi_DmaId) != (u32)-1) {
        MIi_DmaCopy32Async((*(u32 *)GXi_DmaId), (u32)src, (u32)(base + offset), size, NULL, NULL, TRUE);
    } else {
        MIi_CpuCopy32(src, (void *)(base + offset), size);
    }
}

void GX_EndLoadTexPltt(void) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        ((s32 (*)())MI_WaitDma)(t0, -1);
    }
    GX_SetBankForTexPltt(*(u32 *)((u8 *)sTexLoad_gx_load3d + 0xc));
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0xc) = 0;
    *(u32 *)((u8 *)sTexLoad_gx_load3d + 0x8) = 0;
}

#pragma thumb reset

