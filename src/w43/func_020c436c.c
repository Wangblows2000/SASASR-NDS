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

extern UnkRnd_020c436c *data_02126100;
BOOL func_020c1b10(UnkImg_020c436c *img, u32 key);
u32 func_020c1b08(UnkImg_020c436c *img, u32 key);
BOOL func_020c1b40(void *pltt, u32 key);
u32 func_020c1b38(void *pltt, u32 key);

void func_020c436c(UnkRnd_020c436c *r) {
    u32 key;
    data_02126100 = r;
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
        img = data_02126100->img;
        loc = 0;
        if (func_020c1b10(img, 0)) {
            loc = func_020c1b08(img, 0);
        }
        r->imgLoc = loc;
        pltt = data_02126100->pltt;
        loc = 0;
        if (func_020c1b40(pltt, 0)) {
            loc = func_020c1b38(pltt, 0);
        }
        r->plttLoc = loc;
    } else {
        UnkImg_020c436c *img = r->img;
        u32 off;
        if (func_020c1b10(img, key)) {
            off = func_020c1b08(img, key) >> (((s32)(img->attr & 0x700000) >> 20) + 5);
        } else {
            off = 0;
        }
        data_02126100->offset = off;
    }
}

#pragma thumb reset
