#include <nitro/types.h>
#include "libs/DWC/util/util_text.h"
#include "game/Main/MainLoop.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_obj_vram.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/gx/gx_bgcnt.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSystem/g2d/g2d_CharCanvas.h"
#include "libs/NitroSystem/g2d/g2d_Font.h"
#include "libs/NitroSystem/g2d/g2d_TextCanvas.h"

typedef struct UnkFontHdr_0208d190 UnkFontHdr_0208d190;
typedef struct UnkStruct_021203a0_DWCUtilText_CreateBgCanvas UnkStruct_021203a0_DWCUtilText_CreateBgCanvas;
typedef struct UnkStruct_021203a0_DWCUtilText_CreateObjCanvas UnkStruct_021203a0_DWCUtilText_CreateObjCanvas;
typedef struct UnkStruct_021203a0_DWCUtilText_DrawChar UnkStruct_021203a0_DWCUtilText_DrawChar;

struct UnkStruct_021203a0_DWCUtilText_CreateBgCanvas {
    u8 obj[2][8];               /* 0x000 */
    u8 pad10[0x610 - 0x10];
    DWCUtilCanvas bg[2];       /* 0x610 */
    u8 pad670[0x67c - 0x670];
    u8 f67c[2];                 /* 0x67c */
};

struct UnkStruct_021203a0_DWCUtilText_CreateObjCanvas {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
};

struct UnkStruct_021203a0_DWCUtilText_DrawChar {
    u8 obj[2][8];
};

struct UnkFontHdr_0208d190 {
    u16 f0;
    u16 defGlyph;
};

#pragma thumb on

DWCUtilCanvas *DWCUtilText_CreateObjCanvas(s32 screen, s32 w, s32 h, u16 a3, u32 *out, s32 idx) {
    DWCUtilCanvas *o;
    s32 off;
    u32 base;
    o = (DWCUtilCanvas *)DWCUtilStack_Pop((*(UnkStruct_021203a0_DWCUtilText_CreateObjCanvas * *)&sWork_util_text)->queue);
    o->u.obj.width = w;
    o->u.obj.height = h;
    o->u.obj.vram = ((void * (*)(s32, s32, s32, s32 *))DWCUtilObjVram_Alloc)(screen, w * h, a3, &off);
    o->u.obj.charNumber = off;
    *out = NNSi_G2dCalcRequiredOBJ(w, h);
    if (screen == 1) {
        base = 0x6600000;
    } else {
        base = 0x6400000;
    }
    base += off << 7;
    NNS_G2dCharCanvasInitForOBJ1D(o, base, w, h, 4);
    o->charCanvas.vtable->pClear((const struct NNSG2dCharCanvas *)o, 0);
    {
        UnkStruct_021203a0_DWCUtilText_CreateObjCanvas *g = (*(UnkStruct_021203a0_DWCUtilText_CreateObjCanvas * *)&sWork_util_text);
        o->textCanvas.pCanvas = (const NNSG2dCharCanvas *)o;
        o->textCanvas.pFont = (const NNSG2dFont *)g->obj[idx];
    }
    o->textCanvas.hSpace = 1;
    o->textCanvas.vSpace = 1;
    return o;
}

void DWCUtilText_DestroyObjCanvas(u8 *p0) {
    DWCUtilObjVram_Free((void *)*(u32 *)((u8 *)p0 + 0x28));
    DWCUtilStack_Push((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_text) + 0x670), (s32)p0);
}

DWCUtilCanvas *DWCUtilText_CreateBgCanvas(s32 idx, u32 obj) {
    DWCUtilCanvas *e = &(*(UnkStruct_021203a0_DWCUtilText_CreateBgCanvas * *)&sWork_util_text)->bg[idx];
    u32 h = data_020fdee2[idx].v;
    u32 w = kBgCanvasSizes_util_text[idx].v;
    void *dst;

    e->u.obj.vram = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(w * h * 32, 0x20);
    if (idx == 1) {
        *(vu16 *)0x04001008 &= 0xffbf;
        *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | 0xc00);
    } else {
        *(vu16 *)0x04000008 &= 0xffbf;
        *(vu16 *)0x04000008 = (u16)((*(vu16 *)0x04000008 & 0x43) | 0xc00);
    }
    NNS_G2dCharCanvasInitForBG(e, (s32)e->u.obj.vram, w, h, 4);
    dst = (*(UnkStruct_021203a0_DWCUtilText_CreateBgCanvas * *)&sWork_util_text)->obj[obj];
    e->textCanvas.pCanvas = (const NNSG2dCharCanvas *)e;
    e->textCanvas.pFont = dst;
    e->textCanvas.hSpace = 1;
    e->textCanvas.vSpace = 1;
    if (idx == 1) {
        dst = (void *)G2S_GetBG0ScrPtr();
    } else {
        dst = (void *)G2_GetBG0ScrPtr();
    }
    NNS_G2dMapScrToCharText(dst, w, h, 0, 0, 0x20, kBgCharNumbers_util_text[idx], 0xf);
    DWCUtilText_Clear((u8 *)e, 0);
    e->u.bg.uploadTask = ((void * (*)(u32, void *, void *, u32))DWCUtilTask_Add)(1, DWCUtilText_UploadTask, &(*(UnkStruct_021203a0_DWCUtilText_CreateBgCanvas * *)&sWork_util_text)->f67c[idx], 200);
    return e;
}

void DWCUtilText_UploadTask(void *task, u8 *flag) {
    if (*flag == 0) {
        return;
    }
    if (flag == &sWork_util_text->isUploadNeeded[0]) {
        DC_FlushRange(sWork_util_text->bgCanvases[0].u.obj.vram, 0x6000);
        GX_LoadBG0Char((s32)sWork_util_text->bgCanvases[0].u.obj.vram, 0, 0x6000);
    } else {
        DC_FlushRange(sWork_util_text->bgCanvases[1].u.obj.vram, 0x3000);
        GXS_LoadBG0Char((s32)sWork_util_text->bgCanvases[1].u.obj.vram, 0x3000, 0x3000);
    }
    *flag = 0;
}

void DWCUtilText_DestroyBgCanvas(UnkObj_0208d098 *o) {
    ((void (*)(s32, u32))DWCUtilTask_Delete)(1, o->f2c);
    if (o == &(*(UnkObj_0208d098 *)&sWork_util_text->bgCanvases)) {
        MIi_CpuClear16(0, (void *)G2_GetBG0CharPtr(), 0x6000);
    } else {
        MIi_CpuClear16(0, (void *)G2_GetBG0CharPtr(), 0x3000);
    }
    DWCUtilHeap_FreeAndClear((u8 *)&o->f28);
}

void DWCUtilText_DestroyBgCanvasOfScreen(s32 p0) {
    ((s32 (*)())DWCUtilText_DestroyBgCanvas)(((*(u32 *)((u8 *)&sWork_util_text) + 0x610) + ((s32)p0 * 0x30)), ((s32)p0 * 0x30), (*(u32 *)((u8 *)&sWork_util_text) + 0x610));
}

void DWCUtilText_DrawText(UnkStruct_0208d0f8 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    Ent_0208d0f8 *e = self->f1c;
    NNSiG2dTextDirection d = {0, 0};
    switch (e->f0->f8->flags) {
    case 0:
    case 7:
        d.x = 1;
        break;
    case 1:
    case 2:
        d.y = 1;
        break;
    case 3:
    case 4:
        d.x = -1;
        break;
    case 5:
    case 6:
        d.y = -1;
        break;
    }
    NNSi_G2dTextCanvasDrawText((const NNSG2dTextCanvas *)self->f18, a1, a2, a3, a4, (const void *)a5, d);
}

void DWCUtilText_DrawChar(void *dst, s32 x, s32 y, s32 a3, u16 ch, s32 idx) {
    NNS_G2dCharCanvasDrawChar(dst, (const W43Font *)(*(UnkStruct_021203a0_DWCUtilText_DrawChar * *)&sWork_util_text)->obj[idx], x, y, a3, ch);
}

void DWCUtilText_DrawFixedPitch(void *dst, s32 x, s32 y, s32 a3, s32 w, const u16 *str, s32 idx) {
    while (*str != 0) {
        DWCUtilTextWork *s = sWork_util_text;
        u16 g = NNS_G2dFontFindGlyphIndex(&s->fonts[idx], *str);
        s8 *info;
        if (g == 0xffff) {
            g = (*(UnkFontHdr_0208d190 **)&s->fonts[idx])->defGlyph;
        }
        info = (s8 *)NNS_G2dFontGetCharWidthsFromIndex(&s->fonts[idx], g);
        DWCUtilText_DrawChar(dst, x + ((w - info[2]) >> 1), y, a3, *str, idx);
        str++;
        x += w;
    }
}

void DWCUtilText_DrawTextRect(UnkStruct_0208d204 *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    Ent_0208d204 *e = self->f1c;
    NNSiG2dTextDirection d = {0, 0};
    switch (e->f0->f8->b7) {
    case 0:
    case 7:
        d.x = 1;
        break;
    case 1:
    case 2:
        d.y = 1;
        break;
    case 3:
    case 4:
        d.x = -1;
        break;
    case 5:
    case 6:
        d.y = -1;
        break;
    }
    NNSi_G2dTextCanvasDrawTextRect((const NNSG2dTextCanvas *)self->f18, a1, a2, a3, a4, a5, a6, (const void *)a7, d);
}

void DWCUtilText_Clear(u8 *p0, s32 p1) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x14) + 0x4))(p0, p1, *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x14) + 0x4));
}

void DWCUtilText_ArrangeObj(DWCUtilCanvas *src, s32 a1, s32 a2, void *obj, u32 prio) {
    void *oam = (void *)DWCUtilObj_GetOam(obj, 0);
    DWCUtilObj_SetEffect(obj, -1, 0, 0);
    DWCUtilObj_SetModeAndPalette(obj, -1, 0, 0xf);
    DWCUtilObj_SetPriority(obj, -1, prio);
    NNS_G2dArrangeOBJ1D(oam, src->u.obj.width, src->u.obj.height, a1, a2, 0, src->u.obj.charNumber, 2);
}

void DWCUtilText_RequestUpload(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_text);
    if ((s32)p0 == (*(u32 *)((u8 *)&sWork_util_text) + 0x610)) {
        *(u8 *)((u8 *)t0 + 0x67c) = 1;
        return;
    }
    *(u8 *)((u8 *)t0 + 0x67d) = 1;
}

#pragma thumb reset

