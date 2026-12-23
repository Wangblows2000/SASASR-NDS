#ifndef LIBS_NITROSDK_GX_GX_G3C_H
#define LIBS_NITROSDK_GX_GX_G3C_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct GXDLInfo GXDLInfo;

struct GXDLInfo {
    /* 000 */ u8 *curr_cmd;  /* next command byte in the packed command word */
    /* 004 */ u32 *curr_param;  /* next parameter word */
    /* 008 */ u32 *bottom;  /* start of the buffer */
    /* 00c */ u32 length;  /* buffer size in bytes, not checked */
    /* 010 */ BOOL param0_cmd_flg;  /* the packed word ends in a command without parameter and needs one zero word */
};

#ifdef __cplusplus
extern "C" {
#endif

void G3CS_Direct0(u8 *p0, s32 p1);
void G3CS_Direct1(GXDLInfo *o, u8 ch, u32 v);
void G3C_UpdateGXDLInfo(u8 *p0, s32 p1);
void G3C_TexCoord(GXDLInfo *p, fx32 s, fx32 t);
void G3C_Vtx10(GXDLInfo *p, fx32 x, fx32 y, fx32 z);
void G3C_VtxXY(GXDLInfo *p, s32 a, s32 b);
void G3C_VtxXZ(GXDLInfo *p, s32 a, s32 b);
void G3C_TexImageParam(GXDLInfo *p, u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pltt, u32 addr);
void G3C_TexPlttBase(s32 p0, s32 p1, s32 p2);
void G3C_Begin(s32 p0, s32 p1);
void G3C_End(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_GX_GX_G3C_H */
