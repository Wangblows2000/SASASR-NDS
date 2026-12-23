#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_OamSoftwareSpriteDraw.h"
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"

typedef struct UnkStruct_021260e0_CalcSpriteParams_ UnkStruct_021260e0_CalcSpriteParams_;

typedef void (*UVHook_020c2e50)(s32 *s0, s32 *t0, s32 *s1, s32 *t1, s32 hflip, s32 vflip);

struct UnkStruct_021260e0_CalcSpriteParams_ {
    UVHook_020c2e50 hook;
    s32 zOffset;
    s32 enable;
};

#define REG_TEXIMAGE (*(volatile u32 *)0x040004a8)
#define REG_TEXPLTT (*(volatile u32 *)0x040004ac)

#define TEXIMAGE_020c2e50(fmt, s, t, pltt0, addr) \
    (((u32)(addr) >> 3) | ((fmt) << 26) | (1 << 30) | ((s) << 20) | ((t) << 23) | ((pltt0) << 29))

static inline s32 TexS_020c2e50(u16 shape, u16 size)
{
    return gxTexSizeSTbl[shape][size];
}

static inline s32 TexT_020c2e50(u16 shape, u16 size)
{
    return gxTexSizeTTbl[shape][size];
}

#pragma thumb on
void CalcSpriteParams_(const UnkOam_020c2e50 *oam, const UnkImage_020c2e50 *img, u32 texAddr, u32 plttAddr, NNSiG2dSpriteParams *out)
{
    s32 shape = oam->w[0] & 0xc000c000;
#define shapeIdx ((shape & 0xc000) >> 14)
#define sizeIdx ((shape & 0xc0000000) >> 30)
    u16 name = oam->f.charName;
    s32 vflip;
    s32 hflip;
    s32 fmt;
    u16 pal;
    u32 off;

    out->width = NNSi_objSizeWTbl[shapeIdx][sizeIdx];
    out->height = NNSi_objSizeHTbl[shapeIdx][sizeIdx];

    if (img->mapping == 0) {
        REG_TEXIMAGE = TEXIMAGE_020c2e50(img->fmt, img->sizeS, img->sizeT, img->plttUse, texAddr);
        if (img->fmt == 4) {
            name >>= 1;
        }
        out->u0 = (name & (texSize_g2d_OamSoftwareSpriteDraw[img->sizeS] - 1)) << 15;
        out->v0 = (name >> img->sizeS) << 15;
    } else {
        REG_TEXIMAGE = TEXIMAGE_020c2e50(img->fmt, TexS_020c2e50(shapeIdx, sizeIdx), TexT_020c2e50(shapeIdx, sizeIdx), img->plttUse,
                                         texAddr + (name << (((img->mapping & 0x700000) >> 20) + 5)));
        out->u0 = 0;
        out->v0 = 0;
    }
    out->u1 = out->u0 + (out->width << 12);
    out->v1 = out->v0 + (out->height << 12);

    vflip = oam->f.vflip;
    hflip = oam->f.hflip;
    if (hflip) {
        s32 tmp = out->u0;
        out->u0 = out->u1;
        out->u1 = tmp;
    }
    if (vflip) {
        s32 tmp = out->v0;
        out->v0 = out->v1;
        out->v1 = tmp;
    }
    if ((*(UnkStruct_021260e0_CalcSpriteParams_ *)&s_pUVFlipCorrectFunc).hook) {
        (*(UnkStruct_021260e0_CalcSpriteParams_ *)&s_pUVFlipCorrectFunc).hook(&out->u0, &out->v0, &out->u1, &out->v1, hflip, vflip);
    }

    fmt = pltFmtTbl_g2d_OamSoftwareSpriteDraw[oam->f.colorMode];
    pal = oam->f.cParam;
    if (img->extPltt) {
        off = pal << 9;
    } else {
        off = 0;
        if (fmt != 4) {
            off = pal << 5;
        }
    }
    REG_TEXPLTT = (plttAddr + off) >> (4 - (fmt == 2));
}

void NNSi_G2dSetOamSoftEmuAutoZOffsetFlag(s32 p0) {
    *(u32 *)((u8 *)((u8 *)&s_pUVFlipCorrectFunc) + 0x8) = p0;
}

void NNSi_G2dResetOamSoftEmuAutoZOffset(void) {
    *(u32 *)((u8 *)((u8 *)&s_pUVFlipCorrectFunc) + 0x4) = 0;
}

void NNSi_G2dSetOamSoftEmuAutoZOffsetStep(s32 p0) {
    *(u32 *)zOffsetStep_ = p0;
}

s32 NNSi_G2dGetOamSoftEmuAutoZOffsetStep(void) {
    return *(u32 *)zOffsetStep_;
}

#pragma thumb reset

#define REG_TRANS (*(volatile u32 *)0x04000470)
#define REG_SCALE (*(volatile u32 *)0x0400046c)
#define REG_BEGIN (*(volatile u32 *)0x04000500)
#define REG_END (*(volatile u32 *)0x04000504)
#define REG_TEX (*(volatile u32 *)0x04000488)
#define REG_VTX10 (*(volatile u32 *)0x04000490)

static inline void Trans_020c3024(s32 x, s32 y, s32 z)
{
    REG_TRANS = x;
    REG_TRANS = y;
    REG_TRANS = z;
}

static inline void Scale_020c3024(s32 x, s32 y, s32 z)
{
    REG_SCALE = x;
    REG_SCALE = y;
    REG_SCALE = z;
}

static inline void TexCoord_020c3024(s32 s, s32 t)
{
    REG_TEX = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
}

static inline u32 GetRS_020c3024(u32 attr)
{
    u32 rs = attr & 0x300;
    if (rs != 0x100 && rs != 0x300) {
        rs |= attr & 0x30000000;
    }
    return rs;
}

#pragma thumb on
void NNS_G2dDrawOneOam3DDirectWithPosFast(s32 x, s32 y, s32 z, const u32 *oam, s32 a, s32 b, s32 c)
{
    NNSiG2dSpriteParams uv;
    u32 rs;
    s32 zz;

    CalcSpriteParams_((const UnkOam_020c2e50 *)oam, (const UnkImage_020c2e50 *)a, b, c, &uv);

    rs = GetRS_020c3024(*oam);

    if (rs == 0x300) {
        s32 shape = *oam & 0xc000c000;
        s32 w = NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] >> 1;
        s32 h = NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] >> 1;
        if (s_pUVFlipCorrectFunc.enable) {
            zz = (z << 12) + s_pUVFlipCorrectFunc.zOffset;
        } else {
            zz = z << 12;
        }
        Trans_020c3024((x + w) << 12, (y + h) << 12, zz);
    } else {
        if (s_pUVFlipCorrectFunc.enable) {
            zz = (z << 12) + s_pUVFlipCorrectFunc.zOffset;
        } else {
            zz = z << 12;
        }
        Trans_020c3024(x << 12, y << 12, zz);
    }

    Scale_020c3024(uv.width << 12, uv.height << 12, 0x1000);

    REG_BEGIN = 1;
    TexCoord_020c3024(uv.u0, uv.v1);
    REG_VTX10 = 0x10000;
    TexCoord_020c3024(uv.u1, uv.v1);
    REG_VTX10 = 0x10040;
    TexCoord_020c3024(uv.u1, uv.v0);
    REG_VTX10 = 0x40;
    TexCoord_020c3024(uv.u0, uv.v0);
    REG_VTX10 = 0;
    REG_END = 0;

    if (s_pUVFlipCorrectFunc.enable) {
        s_pUVFlipCorrectFunc.zOffset += (*(s32 *)zOffsetStep_);
    }
}
#pragma thumb reset

