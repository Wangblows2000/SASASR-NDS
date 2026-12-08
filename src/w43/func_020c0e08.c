// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

extern u32 data_02124148;
extern u32 data_0212414c;
extern u32 data_02124150;
BOOL func_020c0ce8(void *mgr, void *p1, u32 addr, u32 size);

s32 func_020c0e08(u32 key) {
    u32 addr = (key << 16) >> 13;
    u32 size = ((key & 0x7fff0000) >> 16) << 4;
    u32 is4x4 = (key & 0x80000000) >> 31;
    if (size != 0) {
        if (func_020c0ce8(is4x4 ? &data_0212414c : &data_02124148, &data_02124150, addr, size)) {
            return 0;
        }
        return 1;
    }
    return 2;
}

#pragma thumb reset
