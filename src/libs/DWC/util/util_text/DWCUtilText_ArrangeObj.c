#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u16 f2c;    /* 0x2c */
    u8 w;       /* 0x2e */
    u8 h;       /* 0x2f */
} UnkSrc_0208d284;

extern void *DWCUtilObj_GetOam(void *obj, s32 idx);
extern void DWCUtilObj_SetEffect(void *obj, s32 idx, u32 mode, u32 aff);
extern void DWCUtilObj_SetModeAndPalette(void *obj, s32 idx, u32 mode, u32 pal);
extern void DWCUtilObj_SetPriority(void *obj, s32 idx, u32 prio);
extern void NNS_G2dArrangeOBJ1D(void *oam, u8 w, u8 h, s32 a3, s32 a4, s32 a5, u16 a6, s32 a7);

void DWCUtilText_ArrangeObj(UnkSrc_0208d284 *src, s32 a1, s32 a2, void *obj, u32 prio) {
    void *oam = DWCUtilObj_GetOam(obj, 0);
    DWCUtilObj_SetEffect(obj, -1, 0, 0);
    DWCUtilObj_SetModeAndPalette(obj, -1, 0, 0xf);
    DWCUtilObj_SetPriority(obj, -1, prio);
    NNS_G2dArrangeOBJ1D(oam, src->w, src->h, a1, a2, 0, src->f2c, 2);
}

#pragma thumb reset
