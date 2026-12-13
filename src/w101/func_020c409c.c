#include <nitro/types.h>

#pragma thumb on

typedef union {
    u32 attr01;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 3;
        u32 hFlip : 1;
        u32 vFlip : 1;
        u32 size : 2;
    } b;
} UnkOam_020c409c;

typedef struct {
    u8 pad0[0xc];
    u8 data[1];
} UnkImg_020c409c;

typedef struct {
    u8 pad0[8];
    UnkImg_020c409c *img;   /* 0x08 */
    u8 padc[8];
    s32 f14;                /* 0x14 */
    s32 f18;                /* 0x18 */
    u8 pad1c[8];
    s32 flip;               /* 0x24 */
    u8 pad28[0x18];
    u8 mtx[1];              /* 0x40 */
} UnkRnd_020c409c;

extern UnkRnd_020c409c *data_02126100;
extern const u16 data_020fe170[3][4];
extern const u16 data_020fe158[3][4];
void func_020ce814(void *p);
BOOL func_020c4324(UnkRnd_020c409c *r);
BOOL func_020c4330(UnkRnd_020c409c *r);
void func_020c3024(s32 x, s32 y, s32 z, UnkOam_020c409c *oam, void *img, s32 a, s32 b);

static inline s32 GetX(const UnkOam_020c409c *oam) {
    s32 x = oam->b.x;
    if (x > 0xff) x = (s16)(x | 0xff00);
    return x;
}

static inline s32 GetY(const UnkOam_020c409c *oam) {
    s32 y = oam->b.y;
    if (y > 0x7f) y = (s16)(y | 0xff00);
    return y;
}

void func_020c409c(UnkOam_020c409c *oam) {
    func_020ce814(data_02126100->mtx);
    if (data_02126100->flip) {
        s32 shape = oam->attr01 & 0xc000c000;
        s16 px;
        u16 py;
        u32 h;
        u32 v;
        u32 a;
        u32 hf;
        if (func_020c4324(data_02126100)) {
            s32 t = GetX(oam);
            t += data_020fe170[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30];
            px = (u16)-t;
        } else {
            px = (u16)GetX(oam);
        }
        if (func_020c4330(data_02126100)) {
            s32 t = GetY(oam);
            t += data_020fe158[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30];
            py = -t;
        } else {
            py = GetY(oam);
        }
        hf = oam->b.hFlip;
        h = func_020c4324(data_02126100);
        h ^= hf;
        hf = oam->b.vFlip;
        v = func_020c4330(data_02126100) ^ hf;
        a = oam->attr01;
        a = (a & 0xefffffff) | (h << 28);
        a = (a & 0xdfffffff) | (v << 29);
        oam->attr01 = a;
        func_020c3024((s16)px, (s16)py, -1, oam, data_02126100->img->data, data_02126100->f14, data_02126100->f18);
    } else {
        func_020c3024(GetX(oam), GetY(oam), -1, oam, data_02126100->img->data, data_02126100->f14, data_02126100->f18);
    }
}

#pragma thumb reset
