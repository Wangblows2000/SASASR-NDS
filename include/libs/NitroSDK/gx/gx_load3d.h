#ifndef LIBS_NITROSDK_GX_GX_LOAD3D_H
#define LIBS_NITROSDK_GX_GX_LOAD3D_H

#include <nitro/types.h>
#include "base.h"

typedef struct GxLoad3dStatics GxLoad3dStatics;
typedef struct W47_VramSlot W47_VramSlot;

struct GxLoad3dStatics {
    /* 000 */ u32 unk_0;  /* no user (clear image statics of dead-stripped functions) */
    /* 004 */ u32 sTexLCDCBlk1;  /* LCDC address of the first texture block */
    /* 008 */ u32 sTexPlttLCDCBlk;  /* LCDC address of the texture palette banks */
    /* 00c */ s32 sTexPltt;  /* banks saved by GX_BeginLoadTexPltt */
    /* 010 */ u32 unk_10;  /* no user, same as unk_0 */
    /* 014 */ s32 sTex;  /* banks saved by GX_BeginLoadTex */
    /* 018 */ u32 sTexLCDCBlk2;  /* LCDC address of the second block, 0 if the banks are contiguous */
    /* 01c */ u32 sSzTexBlk1;  /* size of the first block in bytes; only set with a second block */
};

struct W47_VramSlot {
    u32 x0;
    u32 x4;
    u32 base;
    u32 offset;
    u32 addr;
    u32 bank;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sTexPlttStartAddrTable[];
extern u8 sTexStartAddrTable[];
extern u8 data_021027d2[];
extern u8 data_021027d4[];
extern u8 sTexLoad_gx_load3d[];

void GX_BeginLoadTex(void);
void GX_LoadTex(const void *src, u32 ofs, u32 size);
void GX_EndLoadTex(void);
void GX_BeginLoadTexPltt(void);
void GX_LoadTexPltt(const void *src, u32 offset, u32 size);
void GX_EndLoadTexPltt(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_LOAD3D_H */
