#include <w12/wl.h>

#pragma thumb on

BOOL func_0209195c(UnkStruct_wl *);
BOOL func_020917d8(u8);

void func_02044f34(UnkStruct_wl *o) {
    u32 i;
    if (func_0209195c(o)) {
        for (i = 0; i < 4; i++) {
            if (((u8 *)o)[i + 0x3359] != 0) {
                ((u8 *)o)[i + 0x3359] = 0;
                if (func_020917d8(i)) {
                    if (func_02044088(o)) {
                        func_02044104(o);
                    }
                }
            }
        }
    }
}

#pragma thumb reset
