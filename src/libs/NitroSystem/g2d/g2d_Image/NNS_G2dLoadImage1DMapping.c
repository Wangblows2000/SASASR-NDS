#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020c1b58_Img {
    u16 unk0;
    u16 unk2;
    u32 unk4;
    u32 mode;
    u32 unkc;
    u32 size;
    void *data;
} UnkStruct_020c1b58_Img;

typedef struct UnkStruct_020c1b58_Proxy {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
} UnkStruct_020c1b58_Proxy;

void DC_FlushRange(void *p, u32 size);
void GX_BeginLoadTex(void);
void GX_LoadTex(void *src, u32 offset, u32 size);
void GX_EndLoadTex(void);
void GX_LoadOBJ(void *src, u32 offset, u32 size);
void GXS_LoadOBJ(void *src, u32 offset, u32 size);
void NNS_G2dSetImageLocation(UnkStruct_020c1b58_Proxy *proxy, u32 type, u32 addr);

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

void NNS_G2dLoadImage1DMapping(UnkStruct_020c1b58_Img *img, u32 addr, u32 type, UnkStruct_020c1b58_Proxy *proxy) {
    u32 mode = img->mode;
    switch (type) {
    case 0:
        break;
    case 1:
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & 0xffcfffef) | mode;
        break;
    case 2:
        *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffcfffef) | mode;
        break;
    }
    DC_FlushRange(img->data, img->size);
    switch (type) {
    case 0:
        GX_BeginLoadTex();
        GX_LoadTex(img->data, addr, img->size);
        GX_EndLoadTex();
        break;
    case 1:
        GX_LoadOBJ(img->data, addr, img->size);
        break;
    case 2:
        GXS_LoadOBJ(img->data, addr, img->size);
        break;
    }
    if (img->mode == 0) {
        proxy->unkc = ConvSize(img->unk2);
        proxy->unk10 = ConvSize(img->unk0);
    } else {
        proxy->unkc = img->unk2;
        proxy->unk10 = img->unk0;
    }
    proxy->unk14 = img->unk4;
    proxy->unk18 = 0;
    proxy->unk1c = 1;
    proxy->unk20 = img->mode;
    NNS_G2dSetImageLocation(proxy, type, addr);
}

#pragma thumb reset
