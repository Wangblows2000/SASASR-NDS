/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gMBParentWork[];
s32 IsChildAidValid();

s32 MB_CommIsBootable(s32 p0) {
    s32 t0 = *(u32 *)gMBParentWork;
    if (t0 != 0) {
        s32 t1 = IsChildAidValid(p0, t0);
        if (t1 != 0) {
            if (*(u32 *)((u8 *)(*(u32 *)gMBParentWork + ((s32)((u8 *)p0 + -0x1) << 2)) + 0x14e8) == 7) {
                return 1;
            }
        }
    }
    return 0;
}

#pragma thumb reset
