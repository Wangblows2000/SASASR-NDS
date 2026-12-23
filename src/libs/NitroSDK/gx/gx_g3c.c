#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_g3c.h"
#include "libs/NitroSDK/fx/fx_cp.h"

void G3CS_Direct0(u8 *p0, s32 p1) {
    if ((s32)p1 != 0) {
        s32 t0 = *(u32 *)p0;
        if ((*(u32 *)p0 & 3) != 0) {
            *(u32 *)((u8 *)p0 + 0x10) = 1;
        }
    }
    *(u8 *)*(u32 *)p0 = p1;
}

void G3CS_Direct1(GXDLInfo *o, u8 ch, u32 v) {
    o->param0_cmd_flg = 0;
    *o->curr_cmd = ch;
    *o->curr_param = v;
}

#pragma thumb on

void G3C_UpdateGXDLInfo(u8 *p0, s32 p1) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x4) + ((s32)p1 << 2));
    s32 t1 = *(u32 *)p0;
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u32 *)p0 = (t1 + 0x1);
    if ((3 & (t1 + 0x1)) == 0) {
        if (*(u32 *)((u8 *)p0 + 0x10) != 0) {
            *(u32 *)((u8 *)p0 + 0x4) = (t0 + 0x4);
            *(u32 *)t0 = 0;
            *(u32 *)((u8 *)p0 + 0x10) = 0;
        }
        s32 t2 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)((u8 *)p0 + 0x4) = (*(u32 *)((u8 *)p0 + 0x4) + 0x4);
        *(u32 *)p0 = t2;
    }
}

void G3C_TexCoord(GXDLInfo *p, fx32 s, fx32 t) {
    G3CS_Direct1(p, 0x22, (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16));
    G3C_UpdateGXDLInfo((u8 *)p, 1);
}

void G3C_Vtx10(GXDLInfo *p, fx32 x, fx32 y, fx32 z) {
    G3CS_Direct1(p, 0x24, ((x >> 6) & 0x3ff) | (((y >> 6) & 0x3ff) << 10) | (((z >> 6) & 0x3ff) << 20));
    G3C_UpdateGXDLInfo((u8 *)p, 1);
}

void G3C_VtxXY(GXDLInfo *p, s32 a, s32 b) {
    G3CS_Direct1(p, 0x25, (u32)(u16)a | ((u32)(u16)b << 16));
    G3C_UpdateGXDLInfo((u8 *)p, 1);
}

void G3C_VtxXZ(GXDLInfo *p, s32 a, s32 b) {
    G3CS_Direct1(p, 0x26, (u32)(u16)a | ((u32)(u16)b << 16));
    G3C_UpdateGXDLInfo((u8 *)p, 1);
}

void G3C_TexImageParam(GXDLInfo *p, u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pltt, u32 addr) {
    G3CS_Direct1(p, 0x2a, (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pltt << 29));
    G3C_UpdateGXDLInfo((u8 *)p, 1);
}

void G3C_TexPlttBase(s32 p0, s32 p1, s32 p2) {
    s32 v0 = 1;
    if ((s32)p2 != 2) {
        v0 = 0;
    }
    ((s32 (*)())G3CS_Direct1)(p0, 0x2b, ((u32)(s32)p1 >> (4 - v0)), p1);
    G3C_UpdateGXDLInfo((u8 *)p0, 1);
}

void G3C_Begin(s32 p0, s32 p1) {
    G3CS_Direct1((GXDLInfo *)p0, 0x40, p1);
    G3C_UpdateGXDLInfo((u8 *)p0, 1);
}

void G3C_End(s32 p0) {
    G3CS_Direct0((u8 *)p0, 0x41);
    G3C_UpdateGXDLInfo((u8 *)p0, 0);
}

#pragma thumb reset

