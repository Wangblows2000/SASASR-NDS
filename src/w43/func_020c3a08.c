#include <nitro/types.h>

#pragma thumb on

void func_020c35b4(s32 bg, const u32 *p, const void *h, u32 p3);
void func_020c360c(s32 bg, const void *chr, const void *pos);
void func_020c36a8(s32 bg, const void *scr);

void func_020c3a08(s32 bg, const void *scr, const void *chr, const u32 *cfg, const void *pos, u32 p5) {
    if (cfg != 0 && scr != 0) {
        func_020c35b4(bg, cfg, scr, p5);
    }
    if (chr != 0) {
        func_020c360c(bg, chr, pos);
    }
    if (scr != 0) {
        func_020c36a8(bg, scr);
    }
}

#pragma thumb reset
