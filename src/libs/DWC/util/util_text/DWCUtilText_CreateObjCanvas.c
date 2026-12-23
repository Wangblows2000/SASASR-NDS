#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_0208ce9c UnkObj_0208ce9c;

typedef struct {
    void (*f0)(UnkObj_0208ce9c *o, s32 a);
    void (*f4)(UnkObj_0208ce9c *o, s32 a);
} UnkOps_0208ce9c;

struct UnkObj_0208ce9c {
    u8 pad0[0x14];
    UnkOps_0208ce9c *ops;   /* 0x14 */
    void *f18;              /* 0x18 */
    void *f1c;              /* 0x1c */
    s32 f20;                /* 0x20 */
    s32 f24;                /* 0x24 */
    void *f28;              /* 0x28 */
    u16 f2c;                /* 0x2c */
    u8 w;                   /* 0x2e */
    u8 h;                   /* 0x2f */
};

typedef struct {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *sWork_util_text;
extern UnkObj_0208ce9c *DWCUtilStack_Pop(void *q);
extern void *DWCUtilObjVram_Alloc(s32 screen, s32 size, s32 a, s32 *off);
extern u32 NNSi_G2dCalcRequiredOBJ(s32 w, s32 h);
extern void NNS_G2dCharCanvasInitForOBJ1D(UnkObj_0208ce9c *o, u32 addr, s32 w, s32 h, s32 e);

UnkObj_0208ce9c *DWCUtilText_CreateObjCanvas(s32 screen, s32 w, s32 h, u16 a3, u32 *out, s32 idx) {
    UnkObj_0208ce9c *o;
    s32 off;
    u32 base;
    o = DWCUtilStack_Pop(sWork_util_text->queue);
    o->w = w;
    o->h = h;
    o->f28 = DWCUtilObjVram_Alloc(screen, w * h, a3, &off);
    o->f2c = off;
    *out = NNSi_G2dCalcRequiredOBJ(w, h);
    if (screen == 1) {
        base = 0x6600000;
    } else {
        base = 0x6400000;
    }
    base += off << 7;
    NNS_G2dCharCanvasInitForOBJ1D(o, base, w, h, 4);
    o->ops->f4(o, 0);
    {
        UnkStruct_021203a0 *g = sWork_util_text;
        o->f18 = o;
        o->f1c = g->obj[idx];
    }
    o->f20 = 1;
    o->f24 = 1;
    return o;
}

#pragma thumb reset
