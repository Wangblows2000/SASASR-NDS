#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "libs/NitroSDK/gx/gx_bgcnt.h"
#include "libs/NitroSDK/gx/gx_load3d.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

void GX_LoadBGPltt(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t0, p0, (u32)((u8 *)p1 + 0x5000000), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, ((u8 *)p1 + 0x5000000), p2);
}

void GXS_LoadBGPltt(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t0, p0, (u32)((u8 *)p1 + 0x5000400), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, ((u8 *)p1 + 0x5000400), p2);
}

void GX_LoadOBJPltt(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t0, p0, (u32)((u8 *)p1 + 0x5000200), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, ((u8 *)p1 + 0x5000200), p2);
}

void GXS_LoadOBJPltt(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t0, p0, (u32)((u8 *)p1 + 0x5000600), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, ((u8 *)p1 + 0x5000600), p2);
}

void GX_LoadOAM(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t0, p0, (u32)((u8 *)p1 + 0x7000000), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, ((u8 *)p1 + 0x7000000), p2);
}

void GXS_LoadOAM(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t0, p0, (u32)((u8 *)p1 + 0x7000400), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, ((u8 *)p1 + 0x7000400), p2);
}

void GX_LoadOBJ(const void *src, u32 offset, u32 size) {
    u8 *dst = (u8 *)0x06400000;
    u32 dma = (*(u32 *)GXi_DmaId);
    dst += offset;
    if (dma != (u32)-1 && size > 0x30) {
        MIi_DmaCopy32(dma, (u32)src, (u32)dst, size, TRUE);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

void GXS_LoadOBJ(const void *src, u32 offset, u32 size) {
    u8 *dst = (u8 *)0x06600000;
    u32 dma = (*(u32 *)GXi_DmaId);
    dst += offset;
    if (dma != (u32)-1 && size > 0x30) {
        MIi_DmaCopy32(dma, (u32)src, (u32)dst, size, TRUE);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

void GXS_LoadBG0Scr(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2S_GetBG0ScrPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG1Scr(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2_GetBG1ScrPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GXS_LoadBG1Scr(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2S_GetBG1ScrPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG2Scr(s32 p0, s32 p1, s32 p2) {
    s32 t0 = (s32)G2_GetBG2ScrPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG3Scr(s32 p0, s32 p1, s32 p2) {
    s32 t0 = (s32)G2_GetBG3ScrPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x1c) {
            MIi_DmaCopy16(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy16((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG0Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2_GetBG0CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GXS_LoadBG0Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2S_GetBG0CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG1Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2_GetBG1CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GXS_LoadBG1Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = G2S_GetBG1CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG2Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = (s32)G2_GetBG2CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_LoadBG3Char(s32 p0, s32 p1, s32 p2) {
    s32 t0 = (s32)G2_GetBG3CharPtr();
    s32 t1 = *(u32 *)GXi_DmaId;
    if (t1 != -1) {
        if ((u32)(s32)p2 > (u32)0x30) {
            MIi_DmaCopy32(t1, p0, (t0 + (s32)p1), p2, 1);
            return;
        }
    }
    MIi_CpuCopy32((const void *)p0, (void *)(t0 + (s32)p1), p2);
}

void GX_BeginLoadBGExtPltt(void) {
    s32 bank = ((s32 (*)(void))GX_ResetBankForBGExtPltt)();
    (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).bank = bank;
    switch (bank) {
    case 0:
        break;
    case 0x10:
        (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).addr = 0x06880000;
        (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).offset = 0;
        break;
    case 0x40:
        (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).addr = 0x06894000;
        (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).offset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).addr = 0x06890000;
        (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).offset = 0;
        break;
    }
}

void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    void *dst = (void *)((*(W47_VramSlot *)sExtPlttLoad_gx_load2d).addr + offset - (*(W47_VramSlot *)sExtPlttLoad_gx_load2d).offset);
    if ((*(u32 *)GXi_DmaId) != (u32)-1) {
        MIi_DmaCopy32Async((*(u32 *)GXi_DmaId), (u32)src, (u32)dst, size, NULL, NULL, TRUE);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

void GX_EndLoadBGExtPltt(void) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        ((s32 (*)())MI_WaitDma)(t0, -1);
    }
    GX_SetBankForBGExtPltt(*(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0x14));
    *(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0x14) = 0;
    *(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0x10) = 0;
    *(u32 *)((u8 *)sExtPlttLoad_gx_load2d + 0xc) = 0;
}

void GXS_BeginLoadBGExtPltt(void) {
    s32 t0 = ((s32 (*)())GX_ResetBankForSubBGExtPltt)();
    *(u32 *)sExtPlttLoad_gx_load2d = t0;
}

void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size) {
    if ((*(u32 *)GXi_DmaId) != (u32)-1) {
        MIi_DmaCopy32Async((*(u32 *)GXi_DmaId), (u32)src, (u32)(0x06898000 + offset), size, NULL, NULL, TRUE);
    } else {
        MIi_CpuCopy32(src, (void *)(0x06898000 + offset), size);
    }
}

void GXS_EndLoadBGExtPltt(void) {
    s32 t0 = *(u32 *)GXi_DmaId;
    if (t0 != -1) {
        ((s32 (*)())MI_WaitDma)(t0, -1);
    }
    GX_SetBankForSubBGExtPltt(*(u32 *)sExtPlttLoad_gx_load2d);
    *(u32 *)sExtPlttLoad_gx_load2d = 0;
}

#pragma thumb reset

