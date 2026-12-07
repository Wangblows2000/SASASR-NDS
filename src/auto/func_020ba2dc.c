/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020b93f8();
s32 func_020b9420();

s32 func_020ba2dc(s32 p0, s32 p1) {
    if ((s32)p0 != 0) {
        s32 t0 = func_020b93f8();
        if (t0 == 0) {
            s32 t1 = func_020b9420(p0);
            if (t1 == 0) {
                if ((s32)p1 != 0) {
                    s32 t2 = func_020b93f8(p1);
                    if (t2 == 0) {
                        s32 t3 = func_020b9420(p1);
                        if (t3 == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

#pragma thumb reset
