#include <nitro/types.h>

#pragma thumb on

void func_020c3510(s32 bg, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase);
void func_020c3538(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase);
void func_020c3564(s32 bg, s32 w, s32 h, u32 scrBase, u32 chrBase);

void func_020c3738(s32 bg, s32 type, u32 color, s32 w, s32 h, u32 scrBase, u32 chrBase) {
    switch (type) {
    case 0:
        func_020c3510(bg, color, w, h, scrBase, chrBase);
        break;
    case 1:
        func_020c3538(bg, w, h, scrBase, chrBase);
        break;
    case 2:
        func_020c3564(bg, w, h, scrBase, chrBase);
        break;
    }
}

#pragma thumb reset
