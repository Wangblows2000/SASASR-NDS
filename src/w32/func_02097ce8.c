#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 func_02099778(void);
W32Peer *func_020999a4(s32 i);

u32 func_02097ce8(BOOL self) {
    u32 m = 0;
    s32 i;
    for (i = 1; i < func_02099778(); i++) {
        m |= 1 << func_020999a4(i)->unk16;
    }
    if (!self) {
        m |= 1 << func_020996c0()->unk56A;
    }
    return m;
}

#pragma thumb reset
