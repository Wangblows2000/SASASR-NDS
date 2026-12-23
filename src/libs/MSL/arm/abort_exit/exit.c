/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 __console_exit[];
s32 __destroy_global_chain();
s32 __exit();

void exit(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)__console_exit + 0xc);
    if (t0 == 0) {
        __destroy_global_chain(t0);
        s32 t1 = *(u32 *)((u8 *)__console_exit + 0x4);
        if (t1 != 0) {
            ((s32 (*)())t1)(t1);
            *(u32 *)((u8 *)__console_exit + 0x4) = 0;
        }
    }
    __exit(p0);
}

#pragma thumb reset
