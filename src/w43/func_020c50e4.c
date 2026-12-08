#include <nitro/types.h>

#pragma thumb on

typedef struct UnkShape_020c50e4 {
    u32 shape : 8;
    u32 size : 8;
    u32 pad : 16;
} UnkShape_020c50e4;

extern const u8 data_020fe2f8[4][8];
extern u8 data_020fe2ec[];
u32 func_020d022c(u32 x);
void func_020c5000(void *dst, u32 p1, s32 w, s32 h, u32 p4, void *p5, UnkShape_020c50e4 shape);

void func_020c50e4(void *dst, u32 p1, s32 w, s32 h, u32 p4) {
    UnkShape_020c50e4 s;
    s32 sw;
    s32 sh;
    const u8 *ent;
    if (w >= 8) {
        sw = 3;
    } else {
        sw = 31 - func_020d022c(w);
    }
    if (h >= 8) {
        sh = 3;
    } else {
        sh = 31 - func_020d022c(h);
    }
    ent = &data_020fe2f8[sh][sw * 2];
    s.shape = ent[0];
    s.size = ent[1];
    func_020c5000(dst, p1, w, h, p4, data_020fe2ec, s);
}

#pragma thumb reset
