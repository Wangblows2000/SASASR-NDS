#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 func_02099778(void);
W32Peer *func_020999a4(s32 i);
void func_0209a7e0(u8 id);

void func_0209973c(void) {
    s32 i;
    for (i = 0; i < func_02099778(); i++) {
        func_0209a7e0(func_020999a4(i)->unk16);
    }
}

#pragma thumb reset
