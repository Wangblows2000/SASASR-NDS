#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBg_0208cf4c {
    u8 pad0[0x18];
    struct UnkBg_0208cf4c *f18;  /* 0x18 */
    void *f1c;                   /* 0x1c */
    u32 f20;                     /* 0x20 */
    u32 f24;                     /* 0x24 */
    void *f28;                   /* 0x28 */
    void *f2c;                   /* 0x2c */
} UnkBg_0208cf4c;

typedef struct {
    u8 obj[2][8];               /* 0x000 */
    u8 pad10[0x610 - 0x10];
    UnkBg_0208cf4c bg[2];       /* 0x610 */
    u8 pad670[0x67c - 0x670];
    u8 f67c[2];                 /* 0x67c */
} UnkStruct_021203a0;

typedef struct { u16 v; u16 pad; } UnkDim_0208cf4c;

extern UnkStruct_021203a0 *sWork_util_text;
extern UnkDim_0208cf4c data_020fdee2[];
extern UnkDim_0208cf4c kBgCanvasSizes_util_text[];
extern u16 kBgCharNumbers_util_text[];

void *DWCUtilHeap_Alloc(u32 size, u32 align);
void NNS_G2dCharCanvasInitForBG(UnkBg_0208cf4c *e, void *buf, u32 w, u32 h, u32 a);
void *G2S_GetBG0ScrPtr(void);
void *G2_GetBG0ScrPtr(void);
void NNS_G2dMapScrToCharText(void *dst, u32 w, u32 h, u32 a, u32 b, u32 c, u32 d, u32 e);
void DWCUtilText_Clear(UnkBg_0208cf4c *e, u32 v);
void *DWCUtilTask_Add(u32 a, void *fn, void *arg, u32 b);
void DWCUtilText_UploadTask(void);

UnkBg_0208cf4c *DWCUtilText_CreateBgCanvas(s32 idx, u32 obj) {
    UnkBg_0208cf4c *e = &sWork_util_text->bg[idx];
    u32 h = data_020fdee2[idx].v;
    u32 w = kBgCanvasSizes_util_text[idx].v;
    void *dst;

    e->f28 = DWCUtilHeap_Alloc(w * h * 32, 0x20);
    if (idx == 1) {
        *(vu16 *)0x04001008 &= 0xffbf;
        *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | 0xc00);
    } else {
        *(vu16 *)0x04000008 &= 0xffbf;
        *(vu16 *)0x04000008 = (u16)((*(vu16 *)0x04000008 & 0x43) | 0xc00);
    }
    NNS_G2dCharCanvasInitForBG(e, e->f28, w, h, 4);
    dst = sWork_util_text->obj[obj];
    e->f18 = e;
    e->f1c = dst;
    e->f20 = 1;
    e->f24 = 1;
    if (idx == 1) {
        dst = G2S_GetBG0ScrPtr();
    } else {
        dst = G2_GetBG0ScrPtr();
    }
    NNS_G2dMapScrToCharText(dst, w, h, 0, 0, 0x20, kBgCharNumbers_util_text[idx], 0xf);
    DWCUtilText_Clear(e, 0);
    e->f2c = DWCUtilTask_Add(1, DWCUtilText_UploadTask, &sWork_util_text->f67c[idx], 200);
    return e;
}

#pragma thumb reset
