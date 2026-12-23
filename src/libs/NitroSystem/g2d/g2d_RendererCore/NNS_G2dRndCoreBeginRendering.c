#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSurf_020c436c {
    s32 x;
    s32 y;
    u8 pad8[0xc];
    u32 key;
} UnkSurf_020c436c;

typedef struct UnkImg_020c436c {
    u8 pad0[0x20];
    u32 attr;
} UnkImg_020c436c;

typedef struct UnkRnd_020c436c {
    UnkSurf_020c436c *surf;
    u32 unk4;
    UnkImg_020c436c *img;
    void *pltt;
    u32 offset;
    u32 imgLoc;
    u32 plttLoc;
} UnkRnd_020c436c;

extern UnkRnd_020c436c *pTheInstance_;
BOOL NNS_G2dIsImageReadyToUse(UnkImg_020c436c *img, u32 key);
u32 NNS_G2dGetImageLocation(UnkImg_020c436c *img, u32 key);
BOOL NNS_G2dIsImagePaletteReadyToUse(void *pltt, u32 key);
u32 NNS_G2dGetImagePaletteLocation(void *pltt, u32 key);

void NNS_G2dRndCoreBeginRendering(UnkRnd_020c436c *r) {
    u32 key;
    pTheInstance_ = r;
    key = r->surf->key;
    if (key == 0) {
        UnkImg_020c436c *img;
        void *pltt;
        u32 loc;
        *(vu32 *)0x04000440 = 0;
        *(vu32 *)0x04000444 = 0;
        {
            s32 y = -r->surf->y;
            s32 x = -r->surf->x;
            *(vu32 *)0x04000470 = x;
            *(vu32 *)0x04000470 = y;
            *(vu32 *)0x04000470 = 0;
        }
        *(vu32 *)0x04000440 = 1;
        img = pTheInstance_->img;
        loc = 0;
        if (NNS_G2dIsImageReadyToUse(img, 0)) {
            loc = NNS_G2dGetImageLocation(img, 0);
        }
        r->imgLoc = loc;
        pltt = pTheInstance_->pltt;
        loc = 0;
        if (NNS_G2dIsImagePaletteReadyToUse(pltt, 0)) {
            loc = NNS_G2dGetImagePaletteLocation(pltt, 0);
        }
        r->plttLoc = loc;
    } else {
        UnkImg_020c436c *img = r->img;
        u32 off;
        if (NNS_G2dIsImageReadyToUse(img, key)) {
            off = NNS_G2dGetImageLocation(img, key) >> (((s32)(img->attr & 0x700000) >> 20) + 5);
        } else {
            off = 0;
        }
        pTheInstance_->offset = off;
    }
}

#pragma thumb reset
