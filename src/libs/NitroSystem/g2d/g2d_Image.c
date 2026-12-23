#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Image.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/gx/gx_load3d.h"
#include "libs/NitroSDK/os/os_cache.h"

#pragma thumb on
void NNS_G2dInitImageProxy(s32 *p) {
    s32 i;
    for (i = 0; i < 3; i++) p[i] = -1;
}

void NNS_G2dSetImageLocation(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + ((s32)p1 << 2)) = p2;
}

s32 NNS_G2dGetImageLocation(s32 p0, s32 p1) {
    return *(u32 *)((u8 *)p0 + ((s32)p1 << 2));
}

s32 NNS_G2dIsImageReadyToUse(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)p0 + ((s32)p1 << 2)) != -1) {
        return 1;
    }
    return 0;
}

void NNS_G2dInitImagePaletteProxy(NNSG2dImagePaletteProxy *p) {
    s32 i;
    for (i = 0; i < 3; i++) ((s32 *)&p->vramLocation)[i] = -1;
}

s32 NNS_G2dGetImagePaletteLocation(s32 p0, s32 p1) {
    return *(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8);
}

s32 NNS_G2dIsImagePaletteReadyToUse(s32 p0, s32 p1) {
    if (*(u32 *)((u8 *)((s32)p0 + ((s32)p1 << 2)) + 0x8) != -1) {
        return 1;
    }
    return 0;
}

static inline u32 ConvSize(u16 x) {
    switch (x) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    default:
        return 0;
    }
}

void NNS_G2dLoadImage1DMapping(NNSG2dCharacterData *img, u32 addr, u32 type, NNSG2dImageProxy *proxy) {
    u32 mode = img->mapingType;
    switch (type) {
    case 0:
        break;
    case 1:
        *(vu32 *)DSREG(0x04000000) = (*(vu32 *)DSREG(0x04000000) & 0xffcfffef) | mode;
        break;
    case 2:
        *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & 0xffcfffef) | mode;
        break;
    }
    DC_FlushRange(img->pRawData, img->szByte);
    switch (type) {
    case 0:
        GX_BeginLoadTex();
        GX_LoadTex(img->pRawData, addr, img->szByte);
        GX_EndLoadTex();
        break;
    case 1:
        GX_LoadOBJ(img->pRawData, addr, img->szByte);
        break;
    case 2:
        GXS_LoadOBJ(img->pRawData, addr, img->szByte);
        break;
    }
    if (img->mapingType == 0) {
        proxy->attr.sizeS = ConvSize(img->W);
        proxy->attr.sizeT = ConvSize(img->H);
    } else {
        proxy->attr.sizeS = img->W;
        proxy->attr.sizeT = img->H;
    }
    proxy->attr.fmt = img->pixelFmt;
    proxy->attr.bExtendedPlt = 0;
    proxy->attr.plttUse = 1;
    proxy->attr.mappingType = img->mapingType;
    NNS_G2dSetImageLocation((s32)proxy, type, addr);
}

void NNS_G2dLoadImage2DMapping(NNSG2dCharacterData *img, u32 addr, u32 type, NNSG2dImageProxy *proxy) {
    u32 mode = img->mapingType;
    switch (type) {
    case 0:
        break;
    case 1:
        *(vu32 *)DSREG(0x04000000) = (*(vu32 *)DSREG(0x04000000) & 0xffcfffef) | mode;
        break;
    case 2:
        *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & 0xffcfffef) | mode;
        break;
    }
    DC_FlushRange(img->pRawData, img->szByte);
    switch (type) {
    case 0:
        GX_BeginLoadTex();
        GX_LoadTex(img->pRawData, addr, img->szByte);
        GX_EndLoadTex();
        break;
    case 1:
        GX_LoadOBJ(img->pRawData, addr, img->szByte);
        break;
    case 2:
        GXS_LoadOBJ(img->pRawData, addr, img->szByte);
        break;
    }
    if (img->mapingType == 0) {
        proxy->attr.sizeS = ConvSize(img->W);
        proxy->attr.sizeT = ConvSize(img->H);
    } else {
        proxy->attr.sizeS = img->W;
        proxy->attr.sizeT = img->H;
    }
    proxy->attr.fmt = img->pixelFmt;
    proxy->attr.bExtendedPlt = 0;
    proxy->attr.plttUse = 1;
    proxy->attr.mappingType = img->mapingType;
    NNS_G2dSetImageLocation((s32)proxy, type, addr);
}

#pragma thumb reset

