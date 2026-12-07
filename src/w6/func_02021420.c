#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x1fc];
    s32 f208;
    u32 f20c;
    u8 f210;
} UnkStruct_02021420;

extern s32 data_02114d80;
s32 func_020cdacc(void *, void *);
s32 func_020ce1a4(s32, s32);

s32 func_02021420(UnkStruct_02021420 *p) {
    if (p->f210) {
        if (p->f8[0x904] == 0) {
            p->f210 = 0;
        }
    } else if (p->f8[0x904] != 0) {
        s32 d = func_020cdacc(p->f8 + 0x12c, p->f8 + 0xa60);
        if (d < 0) {
            d = -d;
        }
        d = func_020ce1a4(d, data_02114d80) >> 12;
        p->f210 = 1;
        p->f208 += d;
        return d;
    }
    return 0;
}

#pragma thumb reset
