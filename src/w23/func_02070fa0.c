#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fabac[];
void func_020d5208(const void *src, void *dst, u32 n);
u8 func_0206f318(u8 v);
u32 func_02071030(const u8 *p);
u32 func_02071074(u8 v);

void func_02070fa0(const u32 *id, u8 *o, u32 *cfg) {
    func_020d5208(data_020fabac, cfg, 0x58);
    cfg[1] = id[0];
    cfg[2] = id[1];
    if (o[0xd0d] < 6) {
        u32 off = func_0206f318(o[0xd0d]) << 8;
        if (o[off + 0xc0] != 0) {
            cfg[3] = 0;
            cfg[4] = func_02071030(o + off + 0xc0);
            cfg[5] = func_02071074(o[off + 0xd0]);
            cfg[6] = func_02071030(o + off + 0xc4);
            cfg[7] = func_02071030(o + off + 0xc8);
            cfg[8] = func_02071030(o + off + 0xcc);
        } else {
            cfg[3] = 1;
            cfg[4] = 0;
            cfg[5] = 0;
            cfg[6] = 0;
            cfg[7] = 0;
            cfg[8] = 0;
        }
        cfg[11] = 0x240;
        cfg[12] = 0;
    }
}

#pragma thumb reset
