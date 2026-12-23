#ifndef LIBS_NITROSDK_GX_GX_LOAD2D_H
#define LIBS_NITROSDK_GX_GX_LOAD2D_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 sExtPlttLoad_gx_load2d[];

void GX_LoadBGPltt(s32 p0, s32 p1, s32 p2);
void GXS_LoadBGPltt(s32 p0, s32 p1, s32 p2);
void GX_LoadOBJPltt(s32 p0, s32 p1, s32 p2);
void GXS_LoadOBJPltt(s32 p0, s32 p1, s32 p2);
void GX_LoadOAM(s32 p0, s32 p1, s32 p2);
void GXS_LoadOAM(s32 p0, s32 p1, s32 p2);
void GX_LoadOBJ(const void *src, u32 offset, u32 size);
void GXS_LoadOBJ(const void *src, u32 offset, u32 size);
void GXS_LoadBG0Scr(s32 p0, s32 p1, s32 p2);
void GX_LoadBG1Scr(s32 p0, s32 p1, s32 p2);
void GXS_LoadBG1Scr(s32 p0, s32 p1, s32 p2);
void GX_LoadBG2Scr(s32 p0, s32 p1, s32 p2);
void GX_LoadBG3Scr(s32 p0, s32 p1, s32 p2);
void GX_LoadBG0Char(s32 p0, s32 p1, s32 p2);
void GXS_LoadBG0Char(s32 p0, s32 p1, s32 p2);
void GX_LoadBG1Char(s32 p0, s32 p1, s32 p2);
void GXS_LoadBG1Char(s32 p0, s32 p1, s32 p2);
void GX_LoadBG2Char(s32 p0, s32 p1, s32 p2);
void GX_LoadBG3Char(s32 p0, s32 p1, s32 p2);
void GX_BeginLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_EndLoadBGExtPltt(void);
void GXS_BeginLoadBGExtPltt(void);
void GXS_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GXS_EndLoadBGExtPltt(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_LOAD2D_H */
