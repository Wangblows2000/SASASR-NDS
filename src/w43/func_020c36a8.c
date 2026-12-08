#include <nitro/types.h>

#pragma thumb on

typedef struct UnkScr_020c36a8 {
    u16 w;
    u16 h;
    u32 unk4;
    u32 size;
    u8 data[4];
} UnkScr_020c36a8;

extern vu16 *data_020fe358[];
void func_020d752c(const void *addr, u32 size);
void func_020c5918(s32 *w, s32 *h, s32 bg);
void func_020c3a84(void *dst, const UnkScr_020c36a8 *scr, s32 x, s32 y, s32 sx, s32 sy, s32 dw, s32 dh, s32 w, s32 h);

void func_020c36a8(s32 bg, const UnkScr_020c36a8 *scr) {
    s32 bw;
    s32 bh;
    u32 base;
    u32 vram;
    s32 w;
    s32 h;
    base = ((*data_020fe358[bg] & 0x1f00) >> 8) << 11;
    if (bg <= 3) {
        vram = (((*(vu32 *)0x04000000 & 0x38000000) >> 27) << 16) + 0x06000000;
    } else {
        vram = 0x06200000;
    }
    w = (u32)scr->w >> 3;
    h = (u32)scr->h >> 3;
    func_020c5918(&bw, &bh, bg);
    if (bw <= w) {
        w = bw;
    }
    if (bh <= h) {
        h = bh;
    }
    func_020d752c(scr->data, scr->size);
    func_020c3a84((void *)(base + vram), scr, 0, 0, 0, 0, bw, bh, w, h);
}

#pragma thumb reset
