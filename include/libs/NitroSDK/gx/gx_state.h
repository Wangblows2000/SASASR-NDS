#ifndef LIBS_NITROSDK_GX_GX_STATE_H
#define LIBS_NITROSDK_GX_GX_STATE_H

#include <nitro/types.h>
#include "base.h"

typedef struct GXTexStartAddr GXTexStartAddr;
typedef struct GX_State GX_State;
typedef struct GxLoad2dStatics GxLoad2dStatics;

#define VRAMCNT_ENABLE 0x80
#define VRAMCNT_LCDC   0x00
#define GX_DMA_NOT_USE       (-1)
#define GX_CPU_FASTER32_SIZE 0x30  /* 32-bit copies */
#define GX_CPU_FASTER16_SIZE 0x1c  /* 16-bit copies */

typedef enum GXVRam {
    GX_VRAM_A = 1,
    GX_VRAM_B = 2,
    GX_VRAM_C = 4,
    GX_VRAM_D = 8,
    GX_VRAM_E = 16,
    GX_VRAM_F = 32,
    GX_VRAM_G = 64,
    GX_VRAM_H = 128,
    GX_VRAM_I = 256,
    GX_VRAM_ALL = 511
} GXVRam;

struct GXTexStartAddr {
    /* 000 */ u16 blk1;  /* LCDC address of the first block */
    /* 002 */ u16 blk2;  /* LCDC address of the second block or 0 */
    /* 004 */ u16 szBlk1;  /* size of the first block, or 0 without a second block */
};

struct GX_State {
    /* 000 */ u16 lcdc;  /* banks in LCDC (CPU) mode; banks released by another use are added here */
    /* 002 */ u16 bg;  /* main BG */
    /* 004 */ u16 obj;  /* main OBJ */
    /* 006 */ u16 arm7;  /* mapped to the ARM7 */
    /* 008 */ u16 tex;  /* texture image slots */
    /* 00a */ u16 texPltt;  /* texture palette slots */
    /* 00c */ u16 clrImg;  /* clear image colour and depth */
    /* 00e */ u16 bgExtPltt;  /* main BG extended palette */
    /* 010 */ u16 objExtPltt;  /* main OBJ extended palette */
    /* 012 */ u16 sub_bg;  /* sub BG */
    /* 014 */ u16 sub_obj;  /* sub OBJ */
    /* 016 */ u16 sub_bgExtPltt;  /* sub BG extended palette */
    /* 018 */ u16 sub_objExtPltt;  /* sub OBJ extended palette */
};

struct GxLoad2dStatics {
    /* 000 */ s32 sSubBGExtPltt;  /* banks saved by GXS_BeginLoadBGExtPltt */
    /* 004 */ u32 unk_4;  /* no user (OBJ ext palette statics of dead-stripped functions) */
    /* 008 */ u32 unk_8;  /* no user, same */
    /* 00c */ u32 sBGExtPlttLCDCOffset;  /* slot offset of the bank: 0x4000 for G alone, else 0 */
    /* 010 */ u32 sBGExtPlttLCDCBlk;  /* LCDC address of the bank */
    /* 014 */ s32 sBGExtPltt;  /* banks saved by GX_BeginLoadBGExtPltt */
    /* 018 */ u32 unk_18;  /* no user, same */
};

#ifdef __cplusplus
extern "C" {
#endif

void GX_InitGXState(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_STATE_H */
