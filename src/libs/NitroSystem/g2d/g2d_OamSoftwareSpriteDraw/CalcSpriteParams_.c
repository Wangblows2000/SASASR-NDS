#include <nitro/types.h>

typedef struct {
    s32 s0;
    s32 t0;
    s32 s1;
    s32 t1;
    s32 sx;
    s32 sy;
} UnkUV_020c2e50;

typedef struct {
    s32 sizeS;
    s32 sizeT;
    s32 fmt;
    s32 extPltt;
    s32 plttUse;
    s32 mapping;
} UnkImage_020c2e50;

typedef void (*UVHook_020c2e50)(s32 *s0, s32 *t0, s32 *s1, s32 *t1, s32 hflip, s32 vflip);

typedef struct {
    UVHook_020c2e50 hook;
    s32 zOffset;
    s32 enable;
} UnkStruct_021260e0;

extern const u16 NNSi_objSizeWTbl[3][4];
extern const u16 NNSi_objSizeHTbl[3][4];
extern const s32 gxTexSizeSTbl[3][4];
extern const s32 gxTexSizeTTbl[3][4];
extern const s32 pltFmtTbl_g2d_OamSoftwareSpriteDraw[2];
extern UnkStruct_021260e0 s_pUVFlipCorrectFunc;
extern const s32 texSize_g2d_OamSoftwareSpriteDraw[];

#define REG_TEXIMAGE (*(volatile u32 *)0x040004a8)
#define REG_TEXPLTT (*(volatile u32 *)0x040004ac)

typedef union {
    u32 w[2];
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 3;
        u32 hflip : 1;
        u32 vflip : 1;
        u32 size : 2;
        u32 charName : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 affine : 16;
    } f;
} UnkOam_020c2e50;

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
void CalcSpriteParams_(const UnkOam_020c2e50 *oam, const UnkImage_020c2e50 *img, u32 texAddr, u32 plttAddr, UnkUV_020c2e50 *out)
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

    out->sx = NNSi_objSizeWTbl[shapeIdx][sizeIdx];
    out->sy = NNSi_objSizeHTbl[shapeIdx][sizeIdx];

    if (img->mapping == 0) {
        REG_TEXIMAGE = TEXIMAGE_020c2e50(img->fmt, img->sizeS, img->sizeT, img->plttUse, texAddr);
        if (img->fmt == 4) {
            name >>= 1;
        }
        out->s0 = (name & (texSize_g2d_OamSoftwareSpriteDraw[img->sizeS] - 1)) << 15;
        out->t0 = (name >> img->sizeS) << 15;
    } else {
        REG_TEXIMAGE = TEXIMAGE_020c2e50(img->fmt, TexS_020c2e50(shapeIdx, sizeIdx), TexT_020c2e50(shapeIdx, sizeIdx), img->plttUse,
                                         texAddr + (name << (((img->mapping & 0x700000) >> 20) + 5)));
        out->s0 = 0;
        out->t0 = 0;
    }
    out->s1 = out->s0 + (out->sx << 12);
    out->t1 = out->t0 + (out->sy << 12);

    vflip = oam->f.vflip;
    hflip = oam->f.hflip;
    if (hflip) {
        s32 tmp = out->s0;
        out->s0 = out->s1;
        out->s1 = tmp;
    }
    if (vflip) {
        s32 tmp = out->t0;
        out->t0 = out->t1;
        out->t1 = tmp;
    }
    if (s_pUVFlipCorrectFunc.hook) {
        s_pUVFlipCorrectFunc.hook(&out->s0, &out->t0, &out->s1, &out->t1, hflip, vflip);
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
#pragma thumb reset
