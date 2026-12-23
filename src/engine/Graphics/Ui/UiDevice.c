#include <nitro/types.h>
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Memory/Heap.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/mi/mi_dma.h"
#include "libs/NitroSDK/mi/mi_dma_gxcommand.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSystem/g3d/gecom.h"
#include "libs/NitroSystem/gfd/gfd_LinkedListPlttVramMan.h"
#include "libs/NitroSystem/gfd/gfd_LinkedListTexVramMan.h"
#ifdef PLATFORM_DC
#include "dc_vram.h"
#endif

typedef struct UnkRes_02068fc8 UnkRes_02068fc8;
typedef struct UnkStruct_0211bb34_UiDevice_DrawQuad UnkStruct_0211bb34_UiDevice_DrawQuad;
typedef struct UnkStruct_0211bb34_UiDevice_Shutdown UnkStruct_0211bb34_UiDevice_Shutdown;

struct UnkStruct_0211bb34_UiDevice_DrawQuad {
    u32 a, b, c;
    u32 id;
};

struct UnkRes_02068fc8 {
    u32 f0;
    void *f4;
    void *f8;
};

struct UnkStruct_0211bb34_UiDevice_Shutdown {
    s32 f0;
    void *f4;
    void *f8;
};

#pragma thumb on

void UiTextureHandler_Register(s32 p0, s32 p1) {
    UiTextureList_AddBlock((UnkList_020672ec *)gUiTextures, (UnkNode_020672ec *)p1);
}

void UiTextureHandler_Unregister(s32 p0, s32 p1) {
    UiTextureList_RemoveBlock((UiTextureList *)gUiTextures, (UnkNode_020674bc *)p1);
}

void UiTextureHandler_dtor(void) {
}

s32 _ZdlPv();

s32 UiTextureHandler_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

#pragma optimize_for_size on
void *_Znam(u32 size);
#pragma thumb on
void UiDevice_Init(void) {

    s32 irq;
    s32 i;
    s32 x;
    s32 y;
    s32 n;
    void *dst;
    u32 size;
    u32 len;
    u32 dma;
    len = 0;
    irq = ((s32 (*)(void))OS_DisableInterrupts)();
    GX_ResetBankForTexPltt();
    GX_ResetBankForTex();
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    GX_SetBankForLCDC(0x1ff);
    dma = (*(u32 *)GXi_DmaId) > 3 ? (u32)-1 : (*(u32 *)GXi_DmaId);
    n = 0;
#ifdef PLATFORM_DC
    dc_vram_clear_all();
#else
    MIi_DmaFill32(dma, 0x06800000, 0, 0xa4000, TRUE);
#endif
    GX_DisableBankForLCDC();
    ((void (*)(s32))OS_RestoreInterrupts)(irq);
    *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & ~0x60) | 0x20;
    for (i = 0; i < 0x80; i++) {
        sSubScreenOam[i].attr01 = 0;
        *(u32 *)&sSubScreenOam[i].attr2 = 0;
    }
    for (y = 0; y < 0xc0; y += 0x40) {
        for (x = 0; x < 0x100; x += 0x40) {
            sSubScreenOam[n].attr01 = ((u32)(x << 23) >> 7) | ((y & 0xff) | 0xc0000c00);
            sSubScreenOam[n].attr2 = (u16)(0xf000 | ((x / 8) + (y / 8) * 32));
            n++;
        }
    }
    size = 0x400;
    DC_FlushRange(sSubScreenOam, size);
    GXS_LoadOAM((s32)sSubScreenOam, 0, size);
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x70);
    dst = ((void * (*)(void))GX_GetSizeOfTex)();
    Heap_Push(2);
    len = NNS_GfdGetLnkTexVramManagerWorkSize(size >> 2);
    if ((*(UnkRes_02068fc8 *)&gUiDevice).f8 == 0) {
        (*(UnkRes_02068fc8 *)&gUiDevice).f8 = _Znam(len);
    }
    NNS_GfdInitLnkTexVramManager((u32)dst, 0, (u32)(*(UnkRes_02068fc8 *)&gUiDevice).f8, len, TRUE);
    dst = ((void * (*)(void))GX_GetSizeOfTexPltt)();
    len = NNS_GfdGetLnkPlttVramManagerWorkSize(0x100);
    {
        void *buf = (*(UnkRes_02068fc8 *)&gUiDevice).f4;
        if (buf == 0) {
            buf = _Znam(len);
            (*(UnkRes_02068fc8 *)&gUiDevice).f4 = buf;
        }
        NNS_GfdInitLnkPlttVramManager((s32)dst, (s32)buf, len, TRUE);
    }
    Heap_Pop();
}
#pragma thumb reset
#pragma optimize_for_size reset

void _ZdaPv(void *p);
#pragma thumb on
void UiDevice_Shutdown(void) {
    NNS_GfdResetLnkPlttVramState();
    NNS_GfdResetLnkTexVramState();
    GX_ResetBankForTexPltt();
    GX_ResetBankForTex();
#ifdef PLATFORM_DC
    MIi_CpuClearFast(0xc0, DC_VRAM_RANGE(0x07000400, 0x400), 0x400);
#else
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
#endif
    *(vu16 *)DSREG(0x04000304) |= 0x8000;
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    _ZdaPv((*(UnkStruct_0211bb34_UiDevice_Shutdown *)&gUiDevice).f8);
    (*(UnkStruct_0211bb34_UiDevice_Shutdown *)&gUiDevice).f8 = 0;
    _ZdaPv((*(UnkStruct_0211bb34_UiDevice_Shutdown *)&gUiDevice).f4);
    (*(UnkStruct_0211bb34_UiDevice_Shutdown *)&gUiDevice).f4 = 0;
}

void UiDevice_Begin(void) {
    gUiDevice.unk_10 = 0;
    gUiDevice.polygonId = 0;
    sBoundTexture = 0;
    NNS_G3dGeFlushBuffer();
    DSGE(0x04000440, 2);
    DSGE(0x04000454, 0);
    {
        s32 z = gUiDevice.depth;
        DSGE(0x04000470, 0);
        DSGE(0x04000470, 0);
        DSGE(0x04000470, z);
    }
}

void UiDevice_End(void) {
}

void UiDevice_BeginObject(s32 layer) {
    UiRenderer_SetLayer(layer);
    *(u32 *)((u8 *)&sBoundTexture) = 0;
}

#pragma thumb reset

#pragma optimize_for_size on
#define GXFIFO(v) DSGE(0x04000400, v)
/* write one word to the geometry FIFO and append it to the display list */
#define EMIT(v) do { GXFIFO(v); buf[(*cnt)++] = (v); } while (0)
/* same, for the colour command: the opcode goes through a local */
#define EMIT_COLOR(v) do { u32 op = 0x20; GXFIFO(op); buf[(*cnt)++] = op; EMIT(v); } while (0)

#pragma opt_dead_assignments off
#pragma always_inline on
static inline void emit0(UnkStruct_020691d8 *v, u32 alpha, u32 *buf, u16 *cnt) {
    sBoundTexture = (u32)NULL;
    EMIT(0x2a);
    EMIT(0x60000000);
    EMIT(0x2b);
    EMIT(0);
    EMIT(0x29);
    EMIT(0x80c0 | ((*(UnkStruct_0211bb34_UiDevice_DrawQuad *)&gUiDevice).id << 24) | ((alpha << 26) >> 10));
    EMIT(0x40);
    EMIT(1);
    EMIT_COLOR(v[0].col);
    EMIT(0x23);
    EMIT(v[0].x | (v[0].y << 16));
    EMIT(v[0].z);
    EMIT_COLOR(v[1].col);
    EMIT(0x25);
    EMIT(v[1].x | (v[1].y << 16));
    EMIT_COLOR(v[2].col);
    EMIT(0x25);
    EMIT(v[2].x | (v[2].y << 16));
    EMIT_COLOR(v[3].col);
    EMIT(0x25);
    EMIT(v[3].x | (v[3].y << 16));
    EMIT(0x41);
}

static inline void emit1(UnkStruct_020691d8 *v, u32 alpha, u32 *buf, u16 *cnt) {
    EMIT(0x29);
    EMIT(0x80c0 | ((*(UnkStruct_0211bb34_UiDevice_DrawQuad *)&gUiDevice).id << 24) | ((alpha << 26) >> 10));
    EMIT(0x40);
    EMIT(1);
    EMIT(0x22);
    EMIT(v[0].tex);
    EMIT_COLOR(v[0].col);
    EMIT(0x23);
    EMIT(v[0].x | (v[0].y << 16));
    EMIT(v[0].z);
    EMIT(0x22);
    EMIT(v[1].tex);
    EMIT(0x25);
    EMIT(v[1].x | (v[1].y << 16));
    EMIT(0x22);
    EMIT(v[2].tex);
    EMIT(0x25);
    EMIT(v[2].x | (v[2].y << 16));
    EMIT(0x22);
    EMIT(v[3].tex);
    EMIT(0x25);
    EMIT(v[3].x | (v[3].y << 16));
    EMIT(0x41);
}

void UiDevice_DrawQuad(UnkStruct_020691d8 *v, u32 alpha, int mode, u32 arg, u32 *buf, u16 *cnt) {
    u16 lcnt;
    u32 lbuf[32];
    u16 start;
#ifdef PLATFORM_DC
    UnkStruct_020691d8 placed[4];
#endif

    lcnt = 0;
    if (buf == NULL) {
        buf = lbuf;
        cnt = &lcnt;
        lcnt = 0;
    }
    if (alpha == 0)
        goto end;
#ifdef PLATFORM_DC
    v = dc_ui_place(v, placed);     /* both screens share the picture */
    if (v == NULL)
        goto end;
#endif
    start = *cnt;
    switch (mode) {
    case 0:
        emit0(v, alpha, buf, cnt);
        break;
    case 1:
    case 2:
        UiDevice_BindTexture((const UnkMat_02069850 *)arg, buf, cnt);
        emit1(v, alpha, buf, cnt);
        break;
    }
    if (*cnt != start)
        DC_FlushRange(buf + start, (*cnt - start) * 4);
end:;
}
#pragma optimize_for_size reset
#pragma opt_dead_assignments reset
#pragma always_inline reset

void UiDevice_CallDisplayList(s32 p0, s32 p1, s32 p2) {
    UiRenderer_SetLayer(p2);
#ifdef PLATFORM_DC
    if (!dc_ui_place_list((const u32 *)p0, p1))
        return;
#endif
    MI_SendGXCommand(*(u32 *)GXi_DmaId, (const void *)p0, ((s32)p1 << 2));
}

#pragma optimize_for_size on
#define EMIT_02069850(v) do { DSGE(0x04000400, (v)); buf[(*n)++] = (v); } while (0)
void UiDevice_BindTexture(const UnkMat_02069850 *m, u32 *buf, u16 *n) {
    u16 start;
    if (m == (*(const UnkMat_02069850 * *)&sBoundTexture)) {
        return;
    }
    start = *n; if (m->f20 != 0) {
        EMIT_02069850(0x2a);
        EMIT_02069850((m->f2c >> 3) | (m->f4 << 26) | (m->f6 << 20) | (m->f7 << 23) | ((m->f5 == 1 ? 1 : 0) << 29));
    }
    if (m->f10 != 0) {
        EMIT_02069850(0x2b);
        EMIT_02069850(m->f28 >> (4 - (m->f4 == 2)));
    }
    if (*n != start) {
        DC_FlushRange(buf + start, (*n - start) * 4);
    }
    (*(const UnkMat_02069850 * *)&sBoundTexture) = m;
}
#pragma optimize_for_size reset

